module app.game.entity.spring;

namespace entity {
    void Spring::state_dead(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_time_in_state = 0;
            m_time_left_alive = 0;
            m_time_left_dead = m_config.time_to_be_dead();            
            reset_anim("dead");
            sound_position("dead", { (position().x + 8.0F) / app::config::extent().x / 2.0F,
                                     (position().y + 8.0F) / app::config::extent().y / 2.0F });
            sound_play("dead");
        }
        console::log(class_name(), "::state_dead() ", m_time_left_dead, "\n");
        set_anim("dead");

        ++m_time_in_state;

        if (m_time_left_dead == 0) {
            m_next_state = state::Type::idle;
        }
    }
}