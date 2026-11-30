module app.game.entity.lever;

namespace entity {
    void TriggerLever::state_left(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            reset_anim("left");
            anim::source_x(anim("left"), 0);
            anim::speed(anim("left"), 0.5F);
        }
        sprite_is_leftward(true);
        //console::log(class_name(), "::state_left()\n");
        direction({ -1.0F, -1.0F });
        set_anim("left");
        m_time_left_alive = U16_MAX;
        m_time_left_dead = 0;
    }
}