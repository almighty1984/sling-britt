module app.game.entity.lever;

namespace entity {
    void TriggerLever::state_right(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            reset_anim("right");
            anim::source_x(anim("right"), 0);
            anim::speed(anim("right"), 0.5F);
        }
        sprite_is_leftward(false);
        //console::log(class_name(), "::state_right()\n");
        direction({ 1.0F, 1.0F });
        set_anim("right");
        m_time_left_alive = U16_MAX;
        m_time_left_dead = 0;
    }
}