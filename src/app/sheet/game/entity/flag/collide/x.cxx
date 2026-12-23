module app.game.entity.flag;
import app.game.entity;

namespace entity {
    void Flag::collide_x(cAABBInfo our, cAABBInfo other) {
        if (!our.owner or !other.owner) return;
        entity::cType other_type = other.owner->type();
        switch (other_type) {
            case Type::player: {
                m_next_state = state::Type::dead;
                //m_time_left_alive = m_config.time_to_be_alive();
                //console::log(class_name(), " time to be alive: ", m_time_left_alive, "\n");
                //m_time_left_dead = m_config.time_to_be_dead();
                break;
            }
            default: break;
        }
    };
}