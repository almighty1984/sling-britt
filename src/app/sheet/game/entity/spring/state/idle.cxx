module app.game.entity.spring;

namespace entity {
    void Spring::state_idle(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_time_left_dead = 0;
            m_time_left_alive = m_config.time_to_be_alive();
            reset_anim("idle");
        }
    }
}