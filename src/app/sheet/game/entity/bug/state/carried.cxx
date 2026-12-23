module app.game.entity.bug;

namespace entity {
    void Bug::state_carried(cF32 dt) {
        if (!m_parent) {
            m_next_state = state::Type::walk;
            return;
        }
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_time_left_interacting = m_config.time_to_interact();
            m_saved_state = m_prev_state;
            m_is_near_wall_L = m_is_near_wall_R = false;
            m_near_object_L = m_near_object_R = nullptr;
        }
        m_is_on_ground = false;


        if (m_parent->state() == state::Type::duck or !m_parent->is_carrying()) {
            position_add_x(m_parent->sprite_is_leftward() ? -6.0F : 6.0F);

            //velocity({ m_parent->velocity().x, velocity().y });
            //if (sprite_is_leftward()) {
            //    velocity_add_x(-0.5F);
            //    position_add_x(-8.0F);
            //} else {
            //    velocity_add_x(0.5F);
            //    position_add_x(8.0F);
            //}
            //velocity({ velocity().x, -1.0F });

            if (m_parent->is_on_ground()) {
                m_next_state = m_prev_state;
                //if (m_prev_state == state::Type::upended) {
                //    sprite_is_leftward(!sprite_is_leftward());
                //}
            } else {
                if (m_prev_state == state::Type::walk) {
                    m_next_state = state::Type::upended;
                } else {
                    m_next_state = state::Type::walk;
                }
                console::log(class_name(), "::state_carry() next state: ", to_string(m_next_state), "\n");
            }

            m_parent = nullptr;
            return;
        }

        //console::log("entity::Bug::carried ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");

        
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

        //if (m_melee_offset == Vec2F{0.0F, 0.0F}) {
            sprite_is_leftward(m_parent->sprite_is_leftward());
            //sprite_is_leftward(position().x + 16.0F < m_parent->position().x + 8.0F);
            if (anim_type() == anim::Type::upended) {
                sprite_is_leftward(!sprite_is_leftward());
            }
        //}
    }
}