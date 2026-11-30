module app.game.entity.brick;

namespace entity {
    void Brick::state_swim(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;

            sprite_layer(m_start_layer);
        }
        if (m_is_on_ground) {
            deceleration({ 0.05F, 0.05F });
        }
        else {
            deceleration({ 0.0F, 0.0F });
        }
        
        velocity_add_y(acceleration().y);

        acceleration({ 0.05F, 0.05F });
        max_velocity({ 1.0F, 1.0F });
    }
}