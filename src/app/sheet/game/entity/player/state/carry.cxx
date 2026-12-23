module app.game.entity.player;
import app.game.aabb;
import app.game.camera;
import app.game.health;
import app.game.particle_spawn;
import core.console;
import core.input;
import std;

namespace entity {
    void Player::state_carry(cF32 dt) {
        if (m_children.empty() or m_children.back() and
            ((m_children.back()->state() != state::Type::carried and m_children.back()->next_state() != state::Type::carried) or
                                                         m_children.back()->state() == state::Type::dead)) {
            
            if (m_children.back()) {
                console::log(class_name(), "::state_carry() child state: ", to_string(m_children.back()->state()), "\n");
            }

            m_children.clear();
            m_next_state = state::Type::run;
            return;
        }
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_saved_state = m_state;

            if (m_current_anim == anim("jump_spin") or m_current_anim == anim("jump_skid")) {
                reset_anim("jump");
            }
            console::log(class_name(), "::state_carry() child weight: ", m_children.back()->weight(), "\n");

            m_weight = m_config.weight() + m_children.back()->weight();

            m_is_sliding_ground = false;
            m_time_sliding_ground = 0;
            m_time_left_rising = 0;

            sprite_is_hidden(false);
            sprite::is_hidden(m_sling_shot_sprite, true);
            sprite::is_hidden(m_sling_shot_bg_sprite, true);
            sprite::is_hidden(m_target_sprite, true);

            m_water_line_y = 0.0F;

            if (sprite_angle() != 0.0F) {
                sprite_is_leftward(velocity().x < 0.0F);
                sprite_is_upended(false);
                sprite_angle(0.0F);
            }

            for (auto& i : m_aabbs) {
                aabb::is_active(i, aabb::name(i) == aabb::Name::body or aabb::name(i) == aabb::Name::bone);
            }
        }

        //if (is_pressed(key_sprint)) {
        //    console::log(class_name(), "::state_carry() pressed sprint ", max_velocity().x, "\n");
        //}
        //else {
        //    console::log(class_name(), "::state_carry() ", max_velocity().x, "\n");
        //}

        acceleration(start_acceleration());
        deceleration(start_deceleration());

        m_time_left_skidding = 0;

        if (m_is_on_ground) {
            max_velocity_x(m_ground_max_velocity.x * (is_pressed(key_sprint) ? 1.2F : 1.0F));
            acceleration_x(0.2F);
        } else {
            //transform::max_velocity(m_transform, m_air_velocity_limit);
            deceleration_x(0.0F);
            acceleration_x(0.1F);
        }

        velocity_add({ 0.0F, acceleration().y });
        //move_velocity().y += acceleration().y;

        if (!m_is_on_ground) {
            if (velocity().y > acceleration().y) {
                if (is_pressed(key_jump) and !is_locked(key_jump)) {
                    lock(key_jump);
                    if (move_velocity().y != 0.0F) {
                        velocity_add({ 0.0F, move_velocity().y });
                        move_velocity_y(0.0F);
                    }
                    m_is_hovering = true;
                    m_time_left_rising = 0;
                }
            }
        }


        if (move_velocity().y < 0.0F) {
            move_velocity_add_y(acceleration().y);
        }
        
        sprite_texture("res/texture/entity/player/britt_carry.png");

        camera::focus_offset.x = sprite_is_leftward() ? -48.0F : 48.0F;

        direction_x(sprite_is_leftward() ? -1.0F : 1.0F);
        camera::is_idle_recentered = false;
        camera::is_offset_with_direction = true;


        if (m_time_left_bouncing > 0) {
            //console::log("time left bouncing: ", (int)m_time_left_bouncing, "\n");
            --m_time_left_bouncing;
            //if (m_time_left_bouncing == 0 and m_is_on_ground) {
            //    max_velocity(m_ground_max_velocity);
            //}
        }

        if (is_pressed(key_left) and !is_locked(key_left)) {
            //if (velocity().x > -max_velocity().x) {
                velocity_add_x(-acceleration().x);
            //}
            if (!m_is_near_wall_L and !is_pressed(key_sprint)) {
                sprite_is_leftward(true);
            }            
        }
        if (is_pressed(key_right) and !is_locked(key_right)) {
            //if (velocity().x < m_ground_max_velocity.x * (is_pressed(key_sprint) ? 1.2F : 1.0F)) {
                velocity_add_x(acceleration().x);
            //}
            if (!m_is_near_wall_R and !is_pressed(key_sprint)) {
                sprite_is_leftward(false);
            }
        }

        if (is_pressed(key_melee) and !is_locked(key_jump)) {
            if (!is_locked(key_melee)) {
                lock(key_melee);
                melee();
            }
        } else {
            unlock(key_melee);
        }


        if (m_is_on_ground) {
            if (m_time_left_rising == 0 and m_time_left_melee == 0) {
                if (velocity().x >= -acceleration().x and velocity().x <= acceleration().x) {
                    set_anim("idle");
                } else {
                    //console::log(class_name(), "::state_carry() run\n");
                    set_anim("run");
                }

            }
        }

        if (m_is_on_ground) {
            //m_velocity_at_jump = 0.0F;
            m_is_hovering = false;
            if (m_time_left_jump_again > 0) {
                --m_time_left_jump_again;
            } else {
                m_num_jumps = 0;
            }
        }

        if (velocity().y > acceleration().y + (m_is_on_slope ? max_velocity().y : 1.0F)) {
            //if (velocity().y >= 1.0F and !m_is_on_slope) {
            m_is_on_ground = false;
            m_is_on_slope = false;
            //lock(key_down);
        }
        if (m_is_on_slope and velocity().y >= max_velocity().y) {
            m_is_on_slope = false;
        }

        if (is_pressed(key_jump)) {
            if (m_is_on_ground and !is_locked(key_jump)) {
                jump();
            } else {
                if (m_time_left_holding_jump > 0 and velocity().y < 0.0F) {
                    --m_time_left_holding_jump;
                    velocity_add({ 0.0F,-0.3F });
                    //console::log("Player holding jump: ", m_time_left_holding_jump, "\n");
                } else {
                    //release(key_jump);
                    m_time_left_holding_jump = 0;
                }
            }
        } else {
            unlock(key_jump);
            m_is_hovering = false;
        }

        if (anim_type() == anim::Type::sprint or anim_type() == anim::Type::run) {
            anim::is_reverse(m_current_anim, false);

            if (anim_type() == anim::Type::sprint) {
                anim::speed(m_current_anim, std::abs(velocity().x) / 4.0F);
            } else {
                anim::speed(m_current_anim, std::abs(velocity().x) / 5.0F);
            }
            //console::log(class_name(), "::state_run() anim speed: ", anim::speed(m_current_anim), "\n");
            if (velocity().x < 0.0F) {
                if (!sprite_is_leftward()) {
                    anim::is_reverse(m_current_anim, true);
                }
            } else if (velocity().x > 0.0F) {
                if (sprite_is_leftward()) {
                    anim::is_reverse(m_current_anim, true);
                }
            }
            if (anim::speed(m_current_anim) < 0.2F) {
                anim::speed(m_current_anim, 0.2F);
            }
        }


        if (m_is_hovering) {
            cF32 velocity_limit_y = 1.5F;

            if (velocity().y >= velocity_limit_y) {
                velocity_y(velocity_limit_y);
                set_anim("hover");
            }
            if (!sound_is_playing("hover")) {
                sound_position("hover", { position().x - app::config::extent().x / 2.0F,
                                          position().y - app::config::extent().y / 2.0F });
                sound_is_looped("hover", true);
                sound_play("hover");
            }
        } else {
            sound_stop("hover");
        }

        if (is_pressed(key_down) and !is_locked(key_down)) {
            if (!m_children.empty()) {
                if (( sprite_is_leftward() and !m_children.back()->is_near_wall_L()) or
                    (!sprite_is_leftward() and !m_children.back()->is_near_wall_R())
                    ) {
                    
                    m_weight = m_config.weight();
                    lock(key_down);
                    m_next_state = state::Type::run;

                    //m_children.back()->position_add_x(sprite_is_leftward() ? -32.0F : 32.0F);
                    //m_children.back()->parent(nullptr);

                    cF32 vel_x = (m_children.back()->position().x + 16.0F < position().x + 8.0F) ? -2.0F : 2.0F;

                    m_children.back()->velocity_x(velocity().x + vel_x);
                    m_children.back()->velocity_y(velocity().y - 1.0F);

                    console::log(class_name(), "::state_carry() drop carried ", m_children.back()->velocity().x, " ", m_children.back()->velocity().y, "\n");                    
                    
                    time_left_colliding_with(m_children.back(), 20);
                    m_children.back()->time_left_colliding_with(this, 20);
                    m_children.clear();
                    return;
                }
            }
        }

        if (!m_children.empty()) {
            if (m_children.back()->state() == state::Type::swim) {
                m_next_state = state::Type::swim;
                m_children.clear();
            }
            if (m_children.back()->state() == state::Type::hurt) {
                m_next_state = state::Type::run;
                m_children.clear();
            }
        }


        if (is_pressed(key_up) and !is_locked(key_up)) {
            release(key_up);
            
            cVec2F body_extent = Vec2F{ aabb::rect(aabb(aabb::Name::body)).w, aabb::rect(aabb(aabb::Name::body)).h };
            cVec2F center_pos = position() + body_extent / 2.0F;
            cVec2F interact_extent = Vec2F{ 16.0F, 16.0F };

            state::cType state = is_pressed(key_sprint) ? state::Type::run : state::Type::none;

            Vec2F particle_offset{};
            if (sprite_is_leftward()) {
                particle_offset.x = -4.0F;
                particle_offset.y = 6.0F + (is_pressed(key_sprint) ? 2.0F : -7.0F);
            } else {
                particle_offset.x = 4.0F;
                particle_offset.y = 6.0F + (is_pressed(key_sprint) ? 2.0F : -7.0F);
            }

            particle::Info particle_info { .parent = this,
                                           .type = particle::Type::interact,
                                           .position = center_pos - interact_extent / 2.0F + particle_offset,
                                           .velocity = velocity() + move_velocity(),
                                           .state = state };

            particle::spawn(particle_info);
        }
    }
}