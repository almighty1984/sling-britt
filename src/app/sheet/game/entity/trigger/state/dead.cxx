module app.game.entity.lever;

namespace entity {
    void TriggerLever::state_dead(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            reset_anim("dead");
            anim::source_x(anim("dead"), 0);
            anim::speed(anim("dead"), 0.5F);
        }
        //console::log(class_name(), "::state_dead()\n");
        direction({ 0.0F, 0.0F });
        set_anim("dead");
        m_time_left_alive = 0;
        m_time_left_dead = U16_MAX;
    }
}