module app.game.entity.brick;

namespace entity {
    void Brick::state_idle(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;

            m_weight = m_config.weight();
            m_time_in_state = 0;
            m_time_left_alive = U16_MAX;

            m_parent = nullptr;
            m_near_object_D = nullptr;

            sprite_is_hidden(false);
            sprite_layer(m_start_layer);

            for (auto& i : m_aabbs) {
                aabb::is_active(i, true);
            }
            //velocity({});

            console::log(class_name(), "::state_idle() velocity: ", velocity().x, " ", velocity().y, "\n");

            move_velocity({});
            acceleration(start_acceleration());
            deceleration(start_deceleration());
            max_velocity(start_max_velocity());
        }


        /*if (move_velocity().x < 0.0F) {
            move_velocity_x(move_velocity().x + deceleration().x);
        }
        else if (move_velocity().x > 0.0F) {
            move_velocity_x(move_velocity().x - deceleration().x);
        }*/


        //move_velocity({});

        
        velocity_add_y(acceleration().y);


        
        
        if (m_near_object_D and m_near_object_D->type() == Type::brick and m_near_object_D->state() == state::Type::idle) {

            velocity_x(m_near_object_D->velocity().x);
            velocity_y(m_near_object_D->velocity().y);
            //console::log("inputs: ", m_inputs.size(), "\n");

            //if (position().y + 16.0F < m_parent->position().y + 2.0F) {
                //move_velocity({});

            //deceleration({ 0.0F, 0.0F });
        //}

            if (position().y + 16.0F > m_near_object_D->position().y + 1.0F or
                position().y + 16.0F < m_near_object_D->position().y - 1.0F or
                position().x > m_near_object_D->position().x + 16.0F or
                position().x + 16.0F < m_near_object_D->position().x) {
                console::log(class_name(), "::state_idle() parent: null\n");
                m_near_object_D = nullptr;
                m_is_on_ground = false;
                //deceleration(start_deceleration());
                //m_inputs.clear();
            }
        }

        //console::log(class_name(), "::state_idle() num inputs: ", m_inputs.size(), "\n");
                
        // Inputs are objects stacked on top
        //Object* lowest_input = nullptr;
        //for (auto it = m_inputs.begin(); it != m_inputs.end(); ++it) {
        //    if (!*it) continue;
        //    //if (!lowest_input or (*it and (*it)->position_on_level().y > lowest_input->position_on_level().y)) {
        //    //    lowest_input = *it;
        //    //}
        //
        //    if ((*it)->position().y + 16.0F < position().y - 2.0F or
        //        (*it)->position().y + 16.0F > position().y + 2.0F or
        //        (*it)->position().x > position().x + 16.0F or
        //        (*it)->position().x + 16.0F < position().x
        //        ) {
        //
        //        //console::log(class_name(), "::state_idle() brick erase input\n");
        //        it = m_inputs.erase(it);
        //        if (it == m_inputs.end()) {
        //            break;
        //        }
        //    }
        //}
        //if (lowest_input) {
        //    velocity(lowest_input->velocity());
        //}
        /*if (m_is_on_ground) {
            deceleration_x(0.2F);
        }*/

        //for (auto& i : m_inputs) {
        //    if (!lowest_input or (i and i->position_on_level().y > lowest_input->position_on_level().y)) {
        //        lowest_input = i;
        //    }
        //}
       
        m_force.y = m_weight;
        //if (!m_inputs.empty()) {
        //    console::log(class_name(), "::state_idle() inputs: ", m_inputs.size(), "\n");
        //}
        for (auto& i : m_inputs) {
            if (i) {
                m_force.y += i->weight();
            }
        }

        ++m_time_in_state;
        //deceleration_x(0.2F);

        deceleration({});
        if (m_is_on_ground) {
            
            deceleration_x(m_force.y / 10.0F);

            if (m_parent) {
                if (m_original_object_D_position_on_level != Vec2F{} and
                    m_parent->position_on_level().x - m_original_object_D_position_on_level.x != 0.0F) {
                    cF32 diff_x = m_parent->position_on_level().x - m_original_object_D_position_on_level.x;
                    //console::log("diff: ", diff_x, "\n");
                    velocity_add_x(diff_x / 8.0F);
                }
            }
        }
        m_original_object_D_position_on_level = {};
        
        //console::log(class_name(), "::state_idle() dec: ", deceleration().x, "\n");

    }
}