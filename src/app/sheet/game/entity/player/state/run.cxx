module app.game.entity.player;
import app.game.aabb;
import app.game.camera;
import core.console;
import app.game.health;
import app.game.particle_spawn;
import core.input;
import std;

namespace entity {
    void Player::state_run(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_near_object_L = nullptr;
            m_near_object_R = nullptr;
            m_near_object_D = nullptr;

            m_saved_state = m_state;

            m_weight = m_config.weight();
            
            m_is_sliding_ground = false;
            m_time_sliding_ground = 0;
            m_time_left_rising = 0;

            sprite_is_hidden(false);
            sprite::is_hidden(m_sling_shot_sprite, true);
            sprite::is_hidden(m_sling_shot_bg_sprite, true);
            sprite::is_hidden(m_target_sprite, true);

            m_water_line_y = 0.0F;
            /*if (m_prev_state != state::Type::run) {
                m_prev_state = state::Type::run;
                m_next_state = state::Type::run;
                console::log(class_name(), "::state_run()\n");
            }*/
            if (sprite_angle() != 0.0F) {
                //sprite_is_leftward(velocity().x < 0.0F);
                sprite_is_upended(false);
                sprite_angle(0.0F);
            }

            for (auto& i : m_aabbs) {                
                aabb::is_active(i, aabb::name(i) == aabb::Name::body or aabb::name(i) == aabb::Name::bone);
            }
        }
        if (!m_is_on_ground and !m_is_down_thrusting) {
            if (is_pressed(key_up) and is_pressed(key_sprint)) {
                release(key_up);
                m_next_state = state::Type::dive;
                return;
            }
        }

        if (m_is_on_ground) {
            camera::focus_offset = {};
        }
        else {
            camera::focus_offset *= 0.9F;
        }

        //console::log("layer: ", (int)sprite::layer(m_sling_shot_bg_sprite), "\n");

        
        

        //console::log(class_name(), "::state_run() near wall: ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");
                
        sprite_texture("res/texture/entity/player/britt.png");

        direction_x(sprite_is_leftward() ? -1.0F : 1.0F);
        camera::is_idle_recentered = true;
        camera::is_offset_with_direction = false;


        if (is_pressed(key_shoot) and m_time_left_until_down_thrust == 0 and !m_is_down_thrusting and m_state != state::Type::duck) {
            lock(key_shoot);
            if (m_current_anim == anim("jump_spin")) {
                set_anim("jump");
            }
            m_next_state = state::Type::shoot;
            return;            
        }


        if (is_pressed(input::Key::h)) {
            release(input::Key::h);
            health_amount_add(-8.0f);
            console::log(class_name(), "::state_run() heatlh: ", health_amount(), "\n");
        }
        if (is_pressed(input::Key::j)) {
            release(input::Key::j);
            health::amount_add(m_health_id, 8.0f);
            //console::log("heath: ", health::get(m_health_id)->amount, "\n");
        }
        

        if (is_pressed(key_melee) and !is_locked(key_jump)) {
            if (!is_locked(key_melee)) {
                lock(key_melee);                
                melee();
            }
        } else {
            unlock(key_melee);
        }
        //console::log(class_name(), "::state_run() below type: ", to_string(m_below_type), "\n");


        //console::log("player position: ", position().x, " ", position().y, "\n");

        if (m_time_left_bouncing > 0) {
            //console::log("time left bouncing: ", (int)m_time_left_bouncing, "\n");
            --m_time_left_bouncing;
            if (m_time_left_bouncing == 0 and m_is_on_ground) {
                max_velocity(m_ground_max_velocity);
            }
        }


        if (m_time_left_until_down_thrust > 0) {
            --m_time_left_until_down_thrust;
            velocity({});
            move_velocity({});
            if (m_time_left_until_down_thrust > 0) {
                return;
            }
            else if (!m_is_down_thrusting) {
                m_is_down_thrusting = true;
                max_velocity_y(10.0F);
                velocity_y(10.0F);
            }
        }

        if (m_is_down_thrusting) {
            if (m_is_on_ground) {
                m_is_down_thrusting = false;
                m_time_left_hitting_ground = m_time_to_hit_ground;
                reset_anim("hit_ground");
                sound_position("hit_ground", { (position().x +  8.0F) / app::config::extent().x / 2.0F,
                                               (position().y + 24.0F) / app::config::extent().y / 2.0F });
                sound_play("hit_ground");
            } else {
                set_anim("down_thrust");
                return;
            }
        }

        if (m_time_left_hitting_ground > 0) {
            if (m_time_left_hitting_ground == m_time_to_hit_ground) {
                particle::spawn_fan(this, 180.0F, 0.0F, 8, particle::Type::drop_blood,
                                    position() + Vec2F{ 0.0F, 4.0F }, {}, 5.0F,
                                    state::Type::idle);
                particle::spawn_fan(this, 180.0F, 0.0F, 8, particle::Type::drop_blood,
                                    position() + Vec2F{ 0.0F, 4.0F }, {}, 4.0F,
                                    state::Type::idle);

                //camera::init_shake(12, { 16, 24 }, { 24, 32 }, 0.05F);
                camera::init_shake(320, 2, { 24, 32 }, { 64, 64 }, 0.01F);
            }
            --m_time_left_hitting_ground;
            velocity_x(0.0F);
            //velocity_y(0.0F);
            return;
        }


        acceleration(start_acceleration());
        deceleration(start_deceleration());

        if (m_is_on_ground) {
            acceleration_x(start_acceleration().x);
        } else {
            //transform::max_velocity(m_transform, m_air_velocity_limit);
            deceleration_x(0.0F);
            acceleration_x(0.1F);
        }

        velocity_add({ 0.0F, acceleration().y });
        //move_velocity().y += acceleration().y;

        if (move_velocity().y < 0.0F) {
            move_velocity_add_y(acceleration().y);
        }

        if (m_is_on_ground and m_time_left_rising == 0 and
            !is_pressed(key_left) and !is_pressed(key_right) and m_time_left_melee == 0
            //velocity().x >= -acceleration().x and velocity().x <= acceleration().x
            ) {
            set_anim("idle");
        }
       
        if (m_is_on_ground and m_time_left_melee == 0 and m_time_left_skidding == 0) {
            if (is_pressed(key_sprint) and ((velocity().x < 0.0F and  sprite_is_leftward()) or
                                           ((velocity().x > 0.0F and !sprite_is_leftward())))) {
                max_velocity_x(m_ground_max_velocity.x * 1.2F);
            }
            else {
                max_velocity_x(m_ground_max_velocity.x * 1.0F);
            }

            if (velocity().x >= -acceleration().x and velocity().x <= acceleration().x) {
                if (m_time_left_rising == 0) {
                    set_anim("idle");
                }
            } else {
                if ((velocity().x < -m_ground_max_velocity.x and  sprite_is_leftward()) or
                    (velocity().x >  m_ground_max_velocity.x and !sprite_is_leftward())) {
                    set_anim("sprint");
                } else {
                    set_anim("run");
                    
                }
            }
        }

        //console::log(class_name(), "::state_run() ", max_velocity().x, "\n");

        if (is_pressed(key_left) and !is_locked(key_left)) {
            if (!m_is_sliding_ground and velocity().x > -max_velocity().x) {
                //console::log("max_velocity().x: ", max_velocity().x, "\n");
                //console::log("acceleration().x: ", acceleration().x, "\n");
                //console::log("m_ground_max_velocity.x: ", m_ground_max_velocity.x, "\n");
                velocity_add_x(-acceleration().x);
            }

            if (!is_pressed(key_sprint)) {
                if (m_is_on_ground) {
                    if (velocity().x >= 0.0F) {
                        m_time_left_skidding = m_time_to_skid;
                        if (!sprite::is_leftward(m_sprite)) {
                            anim::source_x(anim("skid"), 0);
                        }
                    }
                    if (velocity().x < -2.0F) {
                        m_time_left_skidding = 0.0F;
                    }
                }
                if (!m_is_near_wall_L) {
                    sprite_is_leftward(true);
                }
            }
        }
        if (is_pressed(key_right) and !is_locked(key_right)) {
            if (!m_is_sliding_ground and velocity().x < max_velocity().x) {
                velocity_add_x(acceleration().x);
            }
            if (!is_pressed(key_sprint)) {
                if (m_is_on_ground) {
                    if (velocity().x <= 0.0F) {
                        m_time_left_skidding = m_time_to_skid;
                        if (sprite::is_leftward(m_sprite)) {
                            anim::source_x(anim("skid"), 0);
                        }
                    }
                    if (velocity().x > 2.0F) {
                        m_time_left_skidding = 0.0F;
                    }
                }
                if (!m_is_near_wall_R) {
                    sprite_is_leftward(false);
                }
            }
        }
        if (m_time_left_skidding > 0 and m_time_left_melee == 0) {
            if (m_time_left_skidding == m_time_to_skid and !sound_is_playing("skid")) {
                sound_position("skid", { position().x - app::config::extent().x / 2.0F,
                                         position().y - app::config::extent().y / 2.0F });
                sound_play("skid");
            }
            --m_time_left_skidding;
            set_anim("skid");
            //console::log(class_name(), "::run m_time_left_skidding: ", m_time_left_skidding, "\n");
        }
        else {
            anim::source_x(anim("skid"), 0);
        }



        //console::log("moved y: ", move_velocity().y, "\n");


        if (m_is_on_ground) {
            //m_velocity_at_jump = 0.0F;
            m_is_hovering = false;
            if (m_time_left_jump_again > 0) {
                --m_time_left_jump_again;
            } else {
                m_num_jumps = 0;
            }
        }
        //console::log(class_name(), "::state_run() ", max_velocity().x, "\n");

        if (velocity().y > acceleration().y + (m_is_on_slope ? max_velocity().y : 1.0F)) {
            //if (velocity().y >= 1.0F and !m_is_on_slope) {
            m_is_on_ground = false;
            m_is_on_slope = false;
            //lock(key_down);
        }
        if (m_is_on_slope and velocity().y >= max_velocity().y) {
            m_is_on_slope = false;
        }
        

        if (!m_is_on_ground and m_time_left_melee == 0) {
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
                else if (m_current_anim != anim("jump_spin")) {
                    reset_anim("fall");
                    anim::speed(anim("fall"), velocity().y / 5.0F);
                }
            }
        }
        //console::log(class_name(), "::state_run() is near wall: ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");
        
        if (is_pressed(key_down) and !is_locked(key_down)) {
            if (m_is_on_ground) {
                m_time_left_rising = m_config.time_to_rise();
                m_next_state = state::Type::duck;
            }
            else {                
                console::log(class_name(), "::state_run() down thrust ", m_time_left_rising, "\n");
                release(key_down);
                release(key_jump);
                m_time_left_until_down_thrust = m_time_until_down_thrust;
                
                reset_anim("down_thrust");
                if (sound_is_playing("hover")) {
                    sound_stop("hover");
                }
                sound_position("down_thrust", { (position().x + 8.0F) / app::config::extent().x / 2.0F,
                                                (position().y + 8.0F) / app::config::extent().y / 2.0F });
                sound_play("down_thrust");                
            }
        }
                
        if (is_pressed(key_up) and !is_locked(key_up)) {
            release(key_up);
            cVec2F body_extent = { aabb::rect(aabb(aabb::Name::body)).w, aabb::rect(aabb(aabb::Name::body)).h };
            cVec2F interact_extent = { 16.0F, 16.0F };
            //cVec2F adjustment = { 1.0F, 0.0F };
            cVec2F center_pos = position() + body_extent / 2.0F;

            Vec2F particle_offset{};
            bool is_still = is_pressed(key_sprint) and std::abs(velocity().x) < 2.0F;

            if (sprite_is_leftward()) {
                particle_offset.x = (is_still ? 1.0F : -interact_extent.x / 2.0F - 1.0F);
            }
            else {
                particle_offset.x = (is_still ? 1.0F : interact_extent.x - 1.0F);
                
            }
            particle_offset.y = (is_still ? interact_extent.y / 2.0F : 0.0F);

            if (m_is_on_slope and m_near_object_D) {
                switch (m_near_object_D->type()) {
                    case Type::slope_L_1x1:
                        particle_offset.y += (sprite_is_leftward() ? 8.0F : -8.0F);
                        break;
                    case Type::slope_L_2x1_0:
                    case Type::slope_L_2x1_1:
                        particle_offset.y += (sprite_is_leftward() ? 4.0F : -4.0F);
                        break;
                    case Type::slope_R_1x1:
                        particle_offset.y += (sprite_is_leftward() ? -8.0F : 8.0F);
                        break;
                    case Type::slope_R_2x1_0:
                    case Type::slope_R_2x1_1:
                        particle_offset.y += (sprite_is_leftward() ? -4.0F : 4.0F);
                        break;
                    default:
                        break;
                }
            }


            particle::spawn({ .parent = this,
                              .type = particle::Type::interact,
                              .position = center_pos - interact_extent / 2.0F + particle_offset,
                              .velocity = velocity() + move_velocity()
            });
        }        

        if (m_time_left_lever > 0) {
            --m_time_left_lever;
            set_anim("lever");
            velocity({ 0.0F,0.0F });
        }



        /*if (id == 0) {
            console::log("position: ", position().x, " ", position().y, "\n");
        }*/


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
            }
            else if (velocity().x > 0.0F) {                
                if (sprite_is_leftward()) {
                    anim::is_reverse(m_current_anim, true);
                }
            }
            if (anim::speed(m_current_anim) < 0.2F) {
                anim::speed(m_current_anim, 0.2F);
            }
        }
        


        if (m_is_hovering) {
            cF32 velocity_limit_y = 1.0F;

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


        

        if (anim::source(anim("jump_spin")).x >= anim::source(anim("jump_spin")).w * 4) {
            anim::first_frame(anim("jump_spin"), 4);
        }
        else {
            anim::first_frame(anim("jump_spin"), 0);
        }




        //console::log(start::to_string(m_next_level), "\n");

        if (is_pressed(input::Key::num_5)) {
            release(input::Key::num_5);
            m_prev_state = m_state;
            m_next_state = state::Type::swim;
            m_time_left_until_next_state = 20;
        }


        /*if (m_velocity_at_jump < 0.0F and velocity().x < m_velocity_at_jump) {
            velocity_x(m_velocity_at_jump;
        }
        if (m_velocity_at_jump > 0.0F and velocity().x > m_velocity_at_jump) {
            velocity_x(m_velocity_at_jump;
        }*/

        //console::log("sling_position: ", (position().x - m_sling_position.x), "\n");

        

        if (m_next_state == state::Type::swim) {
            if (m_time_left_until_next_state > 0) --m_time_left_until_next_state;
            if (m_time_left_until_next_state == 0) {
                m_state = state::Type::swim;
                m_is_first_state_update = true;
                sprite::is_upended(m_sprite, sprite::is_leftward(m_sprite));
                sprite::is_leftward(m_sprite) ? sprite::angle(m_sprite, 180.0F) : sprite::angle(m_sprite, 0.0F);
            }
        }
        if (m_next_state == state::Type::sling and m_time_left_until_next_state == 0) {
            m_state = state::Type::sling;
            m_is_first_state_update = true;
        }


        //console::log(class_name(), "::state_run() ", to_string(anim_type()), " ", anim_speed(), "\n");
    }
}