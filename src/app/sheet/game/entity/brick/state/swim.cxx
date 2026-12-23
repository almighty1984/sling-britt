module app.game.entity.brick;

namespace entity {
    void Brick::state_swim(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            
            sprite_layer(m_start_layer);
            m_is_on_ground = false;
            m_is_on_slope = false;
        }
        if (m_is_on_ground) {
            deceleration({ 0.02F, 0.0F });
        }
        else {
            deceleration({ 0.0F, 0.0F });
        }
        
        acceleration({ 0.05F, 0.05F });
        //max_velocity({ 2.0F, 2.0F });

        velocity_add_y(acceleration().y);

        if      (velocity().x < -1.0F) velocity_add_x( 0.2F);
        else if (velocity().x >  1.0F) velocity_add_x(-0.2F);
        if      (velocity().y < -1.0F) velocity_add_y( 0.2F);
        else if (velocity().y >  1.0F) velocity_add_y(-0.2F);
    }
}