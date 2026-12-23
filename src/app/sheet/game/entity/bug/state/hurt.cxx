module app.game.entity.bug;

namespace entity {
    void Bug::state_hurt(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_is_on_ground = m_is_on_slope = false;
            //reset_anim("idle");
            //sprite_angle(0.0F);
            m_time_in_state = 0;
        }
        ++m_time_in_state;

        //console::log(class_name(), "::state_hurt() sprite angle: ", sprite_angle(), "\n");
        //bool is_leftward = (sprite_is_leftward() and anim_type() != anim::Type::upended) or
        //                   (!sprite_is_leftward() and anim_type() == anim::Type::upended);
        //
        //console::log(class_name(), "::state_hurt() is_leftward: ", is_leftward, "\n");

        //console::log(class_name(), "::state_hurt() anim type: ", to_string(anim_type()), "\n");

        

        m_parent = nullptr;
        //console::log("entity::Bug::hurt()\n");
        deceleration({});
        //set_anim("idle");

        if (anim_type() == anim::Type::upended) {
            sprite_angle_add(sprite_is_leftward() ? -20.0F : 20.0F);
            if (sprite_angle() <= 0.0F or sprite_angle() >= 360.0F) {                
                m_next_state = state::Type::walk;
            }
        }
        else {
            sprite_angle_add(sprite_is_leftward() ? 20.0F : -20.0F);
            if (sprite_angle() <= -180.0F or sprite_angle() >= 180.0F) {
                m_next_state = state::Type::upended;                
                sprite_is_leftward(!sprite_is_leftward());
            }
        }
    }
}