module app.game.entity.flag;

namespace entity {
    void Flag::state_dead(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_time_left_alive = 0;
            m_time_left_dead = m_config.time_to_be_dead();
            reset_anim("dead");            
        }
        //console::log(class_name(), "::state_dead() ", m_time_left_dead, "\n");
        set_anim("dead");

        if (m_time_left_dead == 0) {
            m_next_state = state::Type::idle;
        }
    }
}