module app.game.entity.frog;

namespace entity {
    void Frog::state_idle(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            sprite_angle(0.0F);
            sprite_origin(sprite_start_origin());

            if (m_prev_state == state::Type::dead) {
                //m_sensed_state = state::Type::none;
                health_reset();
                sprite_is_leftward(rng::integer(0, 1) ? true : false);
            }
            max_velocity(start_max_velocity());
            m_time_left_to_spawn_sense = m_config.time_to_spawn_sense() + 0;
            m_time_left_to_react = 0;
            m_sensed_state = state::Type::none;

            reset_anim("idle");
            for (auto& i : m_aabbs) {                
                aabb::is_active(i, aabb::name(i) == aabb::Name::body or aabb::name(i) == aabb::Name::bone);
            }
            //m_sensed.clear();
            //m_sensed_offset = {};
        }

        //console::log(class_name(), "::state_idle() sensed state: ", to_string(m_sensed_state), " time left to react: ", m_time_left_to_react, "\n");

        set_anim("idle");

        line::is_hidden(m_tounge_line, true);

        deceleration_x(m_is_on_ground ? start_deceleration().x : 0.0F);

        velocity_add_y(acceleration().y);


        if (m_time_left_to_react > 0) {
            console::log(class_name(), "::state_idle()  time left to react: ", (int)m_time_left_to_react, "\n");
            //console::log(class_name(), "::state_idle() ", (int)m_time_left_to_react, " sensed position : ", m_sensed_offset.x, " ", m_sensed_offset.y, "\n");
            --m_time_left_to_react;
            if (m_time_left_to_react == 0) {
                m_next_state = m_sensed_state;
            }
            return;
        }
        //m_time_left_to_spawn_sense = 10;
        if (m_time_left_to_spawn_sense > 0) {
            --m_time_left_to_spawn_sense;
            if (m_time_left_to_spawn_sense == 0) {
                //console::log("Frog::idle() spawn sense\n");

                m_time_left_to_spawn_sense = m_config.time_to_spawn_sense();

                particle::spawn_fan(this, 0.0F, 360.0F, 24,
                                    particle::Type::sense,
                                    position() + Vec2F{ 6.0F, -4.0F },
                                    velocity(),
                                    Vec2F{2.6F, 1.5F});
            }
        }
        if (m_is_on_ground) {
            for (auto& i : m_sensed) {
                if (!i) continue;

                //if (i->type() == Type::particle_health) {
                //    //if (health::amount(m_health_id) < health::max(m_health_id)) {
                //        console::log("health amount: ", health::amount(m_health_id), " max: ", health::max(m_health_id), "\n");
                //    //}
                //}

                switch (i->type()) {
                    case Type::brick:
                    case Type::bug: {
                        //console::log(class_name(), "::state_idle() sensed brick is enemy: ", is_enemy(i), "\n");
                        bool is_to_melee = (i->state() == state::Type::carried and i->velocity().x != 0.0F) or
                                            i->state() == state::Type::tossed or is_enemy(i);
                        if (is_to_melee) {
                            remove_enemy(i);
                            if (i->state() == state::Type::tossed) {
                                m_time_left_to_react = (int)(std::max(std::abs(i->velocity().x),
                                                                      std::abs(i->velocity().y)) * 1.1F);
                            }
                            else {
                                m_time_left_to_react = 1;
                            }
                            
                            console::log(class_name(), "::state_idle() sensed ", to_string(i->type()), " react time : ", m_time_left_to_react, "\n");
                            m_sensed_state = state::Type::melee;                            
                            m_sensed_offset = (i->position() + Vec2F{ 8.0F, 8.0F }) - (position() + Vec2F{ 6.0F, 6.0F });
                            m_sensed.clear();
                            return;
                        }                        
                        break;
                    }
                    case Type::mole: {
                        if (is_enemy(i)) {
                            console::log(class_name(), "::state_idle() sensed mole enemy\n");
                            m_time_left_to_react = 1;
                            m_sensed_state = state::Type::melee;
                            m_sensed_offset = (i->position() + Vec2F{ 8.0F, 8.0F }) - (position() + Vec2F{ 6.0F, 6.0F });
                            m_sensed.clear();
                            return;
                        }
                        break;
                    }
                    case Type::particle_rock: {                        
                        m_sensed_state = state::Type::melee;
                        m_sensed_offset = (i->position() + Vec2F{ 8.0F, 8.0F }) - (position() + Vec2F{ 6.0F, 6.0F });
                        m_time_left_to_react = (int)std::max(std::abs(i->velocity().x), std::abs(i->velocity().y));
                        console::log(class_name(), "::state_idle() sensed rock time left to react: ", m_time_left_to_react, "\n");
                        m_sensed.clear();
                        return;
                    }
                    case Type::particle_health: {
                        if (health_is_max()) continue;
                        
                        console::log(class_name(), "::state_idle() sensed health\n");
                        m_sensed_state = state::Type::melee;
                        m_sensed_offset = i->position() - (position() + Vec2F{ 6.0F, 6.0F });
                        m_time_left_to_react = 10;

                        m_sensed.clear();
                        return;
                    }
                    case Type::player: {
                        if ((i->state() == state::Type::swim and i->num_jumps() == 0)) continue;
                        
                        console::log(class_name(), "::state_idle() sensed player\n");
                        if (i->state() == state::Type::duck and (i->velocity().x < -1.5F or i->velocity().x > 1.5F)) {
                            //console::log("velocity x: ", i->velocity().x, "\n");
                            //console::log("player sliding ground\n");
                            m_time_left_to_react = 1;
                            m_sensed_state = state::Type::jump;

                            m_sensed_offset = (i->position() + Vec2F{ 0.0F, -32.0F }) - (position() + Vec2F{ 8.0F, 8.0F });
                        } else {

                            m_time_left_to_react = 2;

                            if (i->state() == state::Type::sling) {
                                m_time_left_to_react += std::abs(i->rotation_speed());
                            } else {
                                //m_time_left_to_react = 5 + rng::integer(0, 2);
                                //m_time_left_to_react = std::abs(i->velocity().x / 2.0F);
                            }
                            
                            console::log(class_name(), "::idle() time left to react: ", m_time_left_to_react, "\n");
                            m_sensed_state = state::Type::melee;
                            m_sensed_offset = (i->position() + Vec2F{ 8.0F, 0.0F }) - (position() + Vec2F{ 6.0F, 6.0F });

                            if (i->state() == state::Type::carry) {
                                //m_sensed_offset.y = i->position().y - (position().y - 8.0F);
                            }
                        }
                        m_sensed.clear();
                        return;
                    }
                    default: break;
                }
            }
        }


    }
}