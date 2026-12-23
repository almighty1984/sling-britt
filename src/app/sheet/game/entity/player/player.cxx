module app.game.entity.player;
import app.config;
import app.game.anim;
import app.game.aabb;
import app.game.camera;
import core.console;
import app.game.health;
import core.input;
import app.game.particle_spawn;
import core.sound;
import core.sprite;
import core.transform;
import core.types;

bool is_mouse_steer = false;

namespace entity {
    Player::Player() {
        console::log("Player()\n");
        m_input = input::make();

        m_type = Type::player;
        m_state = m_next_state = state::Type::run;

        load_config("res/entity/player/britt.cfg");

        m_weight = m_config.weight();


        m_sling_shot_sprite = sprite::make("res/texture/sling_shot.png");
        sprite::layer(m_sling_shot_sprite, NUM_VISIBLE_LAYERS - 1);
        sprite::rect(m_sling_shot_sprite, { 0, 0, 32, 32 });
        sprite::origin(m_sling_shot_sprite, { 12, 16 });
        sprite::offset(m_sling_shot_sprite, { -5.0F, -8.0F });
        sprite::is_hidden(m_sling_shot_sprite, true);
        sprite::transform(m_sling_shot_sprite, m_transform);

        m_sling_shot_bg_sprite = sprite::make("res/texture/sling_shot_bg.png");
        sprite::rect(m_sling_shot_bg_sprite, sprite::rect(m_sling_shot_sprite));
        sprite::origin(m_sling_shot_bg_sprite, sprite::origin(m_sling_shot_sprite));
        sprite::offset(m_sling_shot_bg_sprite, sprite::offset(m_sling_shot_sprite));
        sprite::is_hidden(m_sling_shot_bg_sprite, sprite::is_hidden(m_sling_shot_sprite));
        sprite::transform(m_sling_shot_bg_sprite, sprite::transform(m_sling_shot_sprite));

        m_target_sprite = sprite::make("res/texture/entity/particle/target.png");
        sprite::layer(m_target_sprite, NUM_VISIBLE_LAYERS - 1);
        sprite::rect(m_target_sprite, { 0, 0, 16, 16 });
        sprite::origin(m_target_sprite, { 8, 8 });
        sprite::offset(m_target_sprite, { 0.0F, 0.0F });
        sprite::is_hidden(m_target_sprite, true);
        sprite::transform(m_target_sprite, m_transform);

        m_target_anim = anim::make();
        anim::speed(m_target_anim, 0.2F);
        anim::loops(m_target_anim, 0);
        anim::texture_extent(m_target_anim, { 32, 16 });
    }

    Player::~Player() {
        console::log("Player::~Player() input\n");
        input::erase(m_input);
        sprite::erase(m_sling_shot_sprite);
        sprite::erase(m_sling_shot_bg_sprite);
        sprite::erase(m_target_sprite);
        anim::erase(m_target_anim);
    }

    bool Player::hurt(Object* culprit) {
        if (!culprit) return false;
        if (m_time_left_hurt > 0) {
            console::log(class_name(), "::hurt() still hurting: ", m_time_left_hurt, "\n");
            return false;
        }
        m_time_left_hurt = m_config.time_to_hurt();

        Vec2F add_to_position = { 0.0F, 0.0F };

        console::log(class_name(), "::hurt() ", to_string(culprit->type()), "\n");

        switch (culprit->type()) {
            case Type::bee: {
                health_amount_add(-16.0F);
                break;
            }
            case Type::particle_melee: {
                if (!culprit->parent() or culprit->parent() == this) {
                    return false;
                }
                if (culprit->parent()->type() == Type::frog) {
                    health_amount_add(-16.0F);

                    if      (culprit->position().x < position().x + 8.0F) add_to_position.x =  4.0F;
                    else if (culprit->position().x + 8.0F > position().x) add_to_position.x = -4.0F;
                    if      (culprit->position().y < position().y + 8.0F) add_to_position.y =  4.0F;
                    else if (culprit->position().y + 8.0F > position().y) add_to_position.y = -4.0F;
                }
                
                console::log(class_name(), "::hurt() culprit: ", to_string(culprit->parent()->type()), " health: ", health::amount(m_health_id), "\n");
                break;
            }
            case Type::particle_rock: {
                health_amount_add(-16.0F);
                //console::log("\n\nentity::Player::hurt() culprit: ", to_string(culprit->type()), " health: ", health::amount(m_health_id), "\n");
                break;
            }
            case Type::train_saw: {
                health_amount_add(-64.0F);
                break;
            }
        }

        if (m_state == state::Type::ledge) {
            m_next_state = state::Type::run;
        }
        sound_position("hit", { position().x - app::config::extent().x / 2.0F,
                                position().y - app::config::extent().y / 2.0F });
        sound_play("hit");
        position_add(add_to_position);
        return true;
    }

    void Player::interact(Object* object) {
        if (!object or m_time_left_interacting > 0) return;

        m_time_left_interacting = m_config.time_to_interact();
        console::log(class_name(), "::interact ", to_string(object->type()), "\n");

        switch (object->type()) {
            case Type::brick:
            case Type::bug: {
                //if (is_pressed(key_sprint)) return;

                if (object->state() == state::Type::swim) return;

                if (m_state == state::Type::run) {
                    if (!m_children.empty()) {
                        console::log(class_name(), "::interact children not empty\n");
                        return;
                    }                    
                    //object->time_left_interacting(object->config().time_to_interact());
                    
                    //m_weight = m_config.weight() + object->weight();
                    console::log(class_name(), "::interact add_child\n");
                    object->clear_inputs();
                    add_child(object);
                    console::log(class_name(), "::interact object->parent(this)\n");
                    object->parent(this);
                    console::log(class_name(), "::interact object->next_state(state::Type::carried)\n");
                    object->next_state(state::Type::carried);              
                    sound_position("pick_up", { position().x - app::config::extent().x / 2.0F,
                                                position().y - app::config::extent().y / 2.0F });
                    sound_play("pick_up");

                    m_next_state = state::Type::carry;
                }
                else if (object->parent() and m_state == state::Type::carry) {
                    console::log("Player::interact toss\n");
                    if (sprite_is_leftward() and object->is_near_wall_L()) {
                        console::log(class_name(), "::interact nah, near wall L\n");
                        return;
                    }
                    if (!sprite_is_leftward() and object->is_near_wall_R()) {
                        console::log(class_name(), "::interact nah, near wall R\n");
                        return;
                    }
                    remove_child(object);
                    m_next_state = state::Type::run;
                    
                    m_weight = m_config.weight();
                    sprite::layer(object->sprite(), object->start_layer());
                    object->parent(this);
                    if ((sprite_is_leftward() and sum_velocity().x > 0.0F) or
                        (!sprite_is_leftward() and sum_velocity().x < 0.0F)) {

                    } else {
                        object->velocity(velocity() + move_velocity());
                    }
                    //object->position_add_x(object->velocity().x);
                    if (sprite_is_leftward()) {
                        object->velocity_add_x(-2.0F);
                        object->position_add_x(-8.0F);
                    } else {
                        object->velocity_add_x(2.0F);
                        object->position_add_x(8.0F);
                    }
                    //console::log("object->velocity().x: ", object->velocity().x, "\n");

                    object->velocity_add_y(-1.5F);
                    object->position_add_y(-1.0F);
                    object->next_state(state::Type::tossed);
                    //object->time_left_interacting(10);

                    sound_position("toss", { position().x - app::config::extent().x / 2.0F,
                                             position().y - app::config::extent().y / 2.0F });
                    sound_play("toss");
                }
                break;
            }
            case Type::clip_ledge:
            case Type::clip_ledge_L:
            case Type::clip_ledge_R:
            case Type::clip_ledge_L_50: 
            case Type::clip_ledge_R_50: {
                if (m_state == state::Type::carry or 
                    position_on_level().y > object->start_offset().y
                    //or
                    //(!m_is_on_ground and aabb::DR(aabb(aabb::Name::body)).y <= object->start_offset().y)
                    //or 
                    //is_pressed(key_sprint)
                    //or
                    //(aabb::DR(aabb(aabb::Name::body)).x + 1.0F > -camera::position.x + object->start_offset().x and
                    // aabb::UL(aabb(aabb::Name::body)).x - 1.0F < -camera::position.x + object->start_offset().x + 16.0F)
                    //or aabb::DR(aabb(aabb::Name::body)).x > -camera::position.x + object->start_offset().x + 16.0F
                    //or aabb::UL(aabb(aabb::Name::body)).x < -camera::position.x + object->start_offset().x                    
                    ) {
                    return;
                }

                //console::log("aabb h: ", aabb::h(aabb("body")), "\n");
                
                console::log(class_name(), "::interact() ", to_string(object->type()), " ", object->start_offset().y, " ", position_on_level().y + aabb::h(aabb(aabb::Name::body)), "\n");
                
                m_next_state = state::Type::climb;
                press(key_up);
                
                //m_is_wall_to_left = sprite_is_leftward();
                m_is_near_wall_L =  sprite_is_leftward();
                m_is_near_wall_R = !sprite_is_leftward();

                //position().y = object->other_UL.y - 8;
                velocity_y(0.0F);
                break;
            }
            case Type::trigger_lever_off:
            case Type::trigger_lever_on:
            case Type::trigger_lever_off_ccw:
            case Type::trigger_lever_on_ccw: {
                //console::log("aabb h: ", aabb::h(aabb("body")), "\n");
                if (!is_pressed(key_sprint) or m_state == state::Type::carry or m_time_left_lever > 0) return;

                //console::log(class_name(), "::interact()\n");

                m_time_left_lever = m_time_to_lever;
                reset_anim("lever");
                //sprite_is_leftward(object->is_dead());

                if (object->state() == state::Type::left) {
                    object->next_state(state::Type::dead);
                    sprite_is_leftward(false);
                }
                else if (object->state() == state::Type::right) {
                    object->next_state(state::Type::dead);
                    sprite_is_leftward(true);
                }
                else if (object->state() == state::Type::dead) {
                    if (object->prev_state() == state::Type::left) {
                        object->next_state(state::Type::right);
                        sprite_is_leftward(false);
                    }
                    else {
                        object->next_state(state::Type::left);
                        sprite_is_leftward(true);
                    }
                    
                }

                //if (object->time_left_dead() > 0) {
                //    object->time_left_alive(U16_MAX);
                //    object->time_left_dead(0);
                //} else {
                //    object->time_left_dead(U16_MAX);
                //    object->time_left_alive(0);
                //}

                sound_position("lever", { position().x - app::config::extent().x / 2.0F,
                                          position().y - app::config::extent().y / 2.0F });
                sound_play("lever");
                break;
            }
        }
    }

    void Player::spawn_down_thrust(cVec2F position, cVec2F vel_L, cVec2F vel_R) {
        cVec2F dimensions = { 32.0F, 32.0F };        

        particle::cType type = particle::Type::down_thrust;

        cVec2F p = { position.x - dimensions.x / 2.0F, position.y - dimensions.y / 2.0F };

        particle::spawn({ .parent = this,
                          .type = type,
                          .position = p,
                          .velocity = vel_L });
        particle::spawn({ .parent = this,
                          .type = type,
                          .position = p,
                          .velocity = vel_R });
    }


    void Player::update(cF32 dt) {
        //console::log(position_on_level().y + aabb::rect(aabb("body")).h, "\n");
        //console::log(class_name(), "::update() water line y: ", m_water_line_y, "\n");
        
        //console::log(class_name(), "::update() saved state: ", to_string(m_saved_state), "\n");

        //console::log(class_name(), "::update() weight: ", m_weight, "\n");

        if (is_pressed(input::Key::ctrl)) {
            lock(key_up);
            lock(key_down);
            lock(key_left);
            lock(key_right);
        } else {
            if (!is_pressed(key_up))    unlock(key_up);
            if (!is_pressed(key_down))  unlock(key_down);
            if (!is_pressed(key_left))  unlock(key_left);
            if (!is_pressed(key_right)) unlock(key_right);
            if (!is_pressed(key_jump))  unlock(key_jump);            
        }

        if (m_current_anim == anim("sprint") or m_current_anim == anim("run")) {
            if (anim::source(m_current_anim).x == 128 or anim::source(m_current_anim).x == 384) {
                sound_position("step_grass", { position().x - app::config::extent().x / 2.0F,
                                               position().y - app::config::extent().y / 2.0F });
                sound_play("step_grass");
            }
        }

        //sprite_angle(sprite_angle() + 1.0F);
        
        m_force.y = m_weight;
        for (auto& i : m_inputs) {
            if (i) {
                m_force.y += i->weight();
            }
        }
        
        state_update(dt);

        reduce_time_left(1);

        if (m_time_left_melee > 0) {
            --m_time_left_melee;
            if (m_is_on_ground) {
                velocity_x(velocity().x * 0.9F);
            }
        }

        if (velocity().y < 0.0F) {
            m_near_object_D = nullptr;
        }

        //console::log(class_name(), "::update() layer: ", (int)m_start_layer, "\n");

        //if (m_force.y > m_weight) {
        //    F32 dec_y = (m_force.y / m_weight) / 100.0F;
        //    //console::log(class_name(), "::update() force y dec: ", dec_y, "\n");
        //    m_force.y -= dec_y;
        //}

        //if (m_near_object_L) {
        //    if (position_on_level().y + aabb_rect(aabb::Name::body).h < m_near_object_L->start_offset().y - 1.0F or
        //        position_on_level().y > m_near_object_L->start_offset().y + 16.0F + 1.0F) {
        //        m_is_near_wall_L = false;
        //        m_near_object_L = nullptr;
        //    }
        //}
        //if (m_near_object_R) {
        //    if (position_on_level().y + aabb_rect(aabb::Name::body).h < m_near_object_R->start_offset().y - 1.0F or
        //        position_on_level().y > m_near_object_R->start_offset().y + 16.0F + 1.0F) {
        //        m_is_near_wall_R = false;
        //        m_near_object_R = nullptr;
        //    }
        //}
        //console::log(class_name(), "::update() is near walls: ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");
        m_is_near_wall_L = m_is_near_wall_R = false;

        //console::log(class_name(), "::update() weight: ", m_weight, " children: ", m_children.size(), "\n");
        
        //console::log("Player::update() anim source x: ", anim::source(m_current_anim).x, "\n");
        sprite_rect(anim::source(m_current_anim));

        health_layer(m_start_layer);
        if (health_amount() <= 0.0F) {
            m_next_state = state::Type::dead;
        }

        //console::log("is to write save: ", m_is_to_write_save, "\n");

        
        //console::log("level pos: ", position_difference(level_transform).x, "\n");

        if (is_pressed(input::Key::m)) {
            release(input::Key::m);
            is_mouse_steer = !is_mouse_steer;
            release(key_up);
            release(key_down);
            release(key_right);
            release(key_left);
            release(key_melee);
            release(key_jump);
            release(key_sprint);
        }

        if (is_pressed(input::Key::b)) {
            release(input::Key::b);
            particle::spawn_fan(this, 170.0F, 10.0F, 10,
                                particle::Type::drop_blood,
                                position() + Vec2F{ 6.0F, -4.0F },
                                velocity() + move_velocity(), 3.0F,
                                state::Type::idle);
            particle::spawn_fan(this, 170.0F, 10.0F, 7,
                                particle::Type::drop_blood,
                                position() + Vec2F{ 6.0F, -4.0F },
                                velocity() + move_velocity(), 2.5F,
                                state::Type::idle);
        }

        if (is_pressed(input::Key::n)) {
            release(input::Key::n);
            particle::spawn_fan(this, 170.0F, 10.0F, 10,
                                particle::Type::drop_water,
                                position() + Vec2F{ 6.0F, -4.0F },
                                velocity() + move_velocity(), 3.0F,
                                state::Type::idle);
            particle::spawn_fan(this, 170.0F, 10.0F, 7,
                                particle::Type::drop_water,
                                position() + Vec2F{ 6.0F, -4.0F },
                                velocity() + move_velocity(), 2.5F,
                                state::Type::idle);
        }
        
        if (!is_mouse_steer) return;

        cF32 mouse_up = app::config::extent().y / 2.0F - 32.0F;
        cF32 mouse_down = app::config::extent().y / 2.0F + 32.0F;
        cF32 mouse_left = app::config::extent().x / 2.0F - 40.0F;
        cF32 mouse_right = app::config::extent().x / 2.0F + 40.0F;
        cVec2F sprint_limit = { 80.0F, 32.0F };

        release(key_up);
        release(key_down);
        release(key_right);
        release(key_left);
        release(key_melee);
        release(key_jump);
        release(key_sprint);

        if (input::mouse.x < mouse_left) {
            press(key_left);
            if (app::config::extent().x / 2.0F - input::mouse.x > sprint_limit.x) {
                press(key_sprint);
            }
        } else if (input::mouse.x > mouse_right) {
            press(key_right);
            if (input::mouse.x - app::config::extent().x / 2.0F > sprint_limit.x) {
                press(key_sprint);
            }
        }
        if (input::mouse.y < mouse_up) {
            press(key_up);
            if (app::config::extent().y / 2.0F - input::mouse.y > sprint_limit.y) {
                press(key_sprint);
            }
        } else if (input::mouse.y > mouse_down) {
            press(key_down);
            if (input::mouse.y - app::config::extent().y / 2.0F > sprint_limit.y) {
                press(key_sprint);
            }
        }
        if (is_pressed(input::Button::left)) {
            press(key_melee);
        }
        if (is_pressed(input::Button::right)) {
            press(key_jump);
        }
    }
}