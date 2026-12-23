module app.game.entity.brick;

namespace entity {
    void Brick::state_carried(cF32 dt) {
        if (!m_parent or m_parent->state() != state::Type::carry) {
            position_add_x(m_parent->sprite_is_leftward() ? -6.0F : 6.0F);

            console::log(class_name(), "::state_carried() dropped by parent ", velocity().x, " ", velocity().y, "\n");
            m_parent = nullptr;
            m_next_state = state::Type::idle;
            return;
        }
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_time_left_interacting = m_config.time_to_interact();
            
            //m_force.y = 1.0F;
            m_inputs.clear();

            m_weight = m_config.weight();

            sprite_layer(m_parent->start_layer() + 1);
        }
        m_is_on_ground = false;
        //console::log(class_name(), "::state_carried() is near wall: ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");
        
        //console::log(class_name(), "::state_carried() ", velocity().x, " ", velocity().y, "\n");

        velocity(m_parent->velocity());
        move_velocity({});

        const bool is_parent_leftward = sprite::is_leftward(m_parent->sprite());

        if (m_parent->time_left_melee() == m_parent->config().time_to_melee() - 1) {
            m_melee_offset.x = m_parent->time_left_melee() * 1.0F;
            m_melee_offset.y = m_parent->time_left_melee() * 2.0F;
        }
        //console::log(class_name(), "::state_carried() parent time melee: ", m_parent->time_left_melee(), " ", m_parent->config().time_to_melee(), "\n");
        //console::log(class_name(), "::state_carried() m_melee_offset: ", m_melee_offset, "\n");

        Vec2F carry_offset = { 10.0F + (is_parent_leftward ? 0.0F : -2.0F) - m_melee_offset.x,
                               m_melee_offset.y };

        if (m_melee_offset.x > 0.0F) {
            if (m_parent->time_left_melee() < 2) {
                console::log(class_name(), " melee offset x: ", m_melee_offset.x, "\n");
                m_melee_offset.x -= 2.0F;
                if (m_melee_offset.x < 0.1F) {
                    m_melee_offset.x = 0.0F;
                }
            }
            for (auto& i : m_aabbs) {
                aabb::is_active(i, m_melee_offset.x <= 0.0F);
            }
        }
        if (m_melee_offset.y > 0.0F) {
            if (m_parent->time_left_melee() < 2) {
                m_melee_offset.y -= 2.0F;
                if (m_melee_offset.y < 0.1F) {
                    m_melee_offset.y = 0.0F;
                }
            }
        }

        
        if (is_parent_leftward) {            
            if (position().x > m_parent->position().x - carry_offset.x) {
                cF32 diff_x = (m_parent->position().x - carry_offset.x) - position().x;
                velocity_add_x(diff_x / 4.0F);
            } else {
                position_x(m_parent->position().x - carry_offset.x);
            }
        } else {            
            if (position().x < m_parent->position().x + carry_offset.x) {
                cF32 diff_x = (m_parent->position().x + carry_offset.x) - position().x;
                velocity_add_x(diff_x / 4.0F);
            } else {
                position_x(m_parent->position().x + carry_offset.x);
            }
        }

        if (position().y < m_parent->position().y + carry_offset.y) {
            cF32 diff_y = (m_parent->position().y + carry_offset.y) - position().y;
            velocity_add_y(diff_y / 4.0F);
        } else {
            position_y(m_parent->position().y + carry_offset.y);
        }

        //sprite_is_leftward(position().x + 16.0F < m_parent->position().x + 8.0F);

        position_y(m_parent->position().y + 4.0F);
        if (m_parent->state() == state::Type::duck) {
            position_add_y(4.0F);
        }
        //if (!m_parent->is_carrying()) {
        //    
        //    velocity({ m_parent->velocity().x, velocity().y });
        //    if (sprite_is_leftward()) {
        //        velocity_add_x(-0.5F);
        //        position_add_x(-8.0F);
        //    } else {
        //        velocity_add_x(0.5F);
        //        position_add_x(8.0F);
        //    }
        //    velocity_y(-1.0F);
        //    m_parent = nullptr;
        //    m_is_first_state_update = true;
        //    m_next_state = state::Type::idle;
        //}
    }
}