module app.game.entity.frog;

namespace entity {
    void Frog::state_stunned(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            
            //m_sensed.clear();

            //m_sensed_offset = {};
            reset_anim("stunned");
            for (auto& i : m_aabbs) {
                aabb::is_active(i, aabb::name(i) == aabb::Name::body or aabb::name(i) == aabb::Name::bone);
            }
            m_time_left_until_next_state = m_time_to_be_in_state;
        }
        set_anim("stunned");

        deceleration(m_is_on_ground ? start_deceleration() : Vec2F{});
        
        line::is_hidden(m_tounge_line, true);

        velocity_add_y(acceleration().y);



        console::log(class_name(), "::state_stunned() time left: ", m_time_left_until_next_state, "\n");

        if (m_time_left_until_next_state > 0) {
            --m_time_left_until_next_state;
        }
        if (m_is_on_ground and m_time_left_until_next_state == 0) {
            m_time_in_state = 0;
            m_next_state = state::Type::idle;
        }
    }
}