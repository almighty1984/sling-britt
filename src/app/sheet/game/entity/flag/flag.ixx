export module app.game.entity.flag;
import app.game.anim;
import core.console;
import app.game.entity;

export namespace entity {
    class Flag : public Object {
    public:
        const char* class_name() override { return "entity::Flag"; }

        void collide_x(aabb::cInfo our, aabb::cInfo other) override {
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
            }
        };
        void collide_y(aabb::cInfo our, aabb::cInfo other) override {
            collide_x(our, other);
        };

        void state_dead(cF32 dt) override;
        void state_idle(cF32 dt) override;

        void update(cF32 dt) override {
            //console::log(class_name(), "::update() sprite layer: ", (int)sprite_layer(), "\n");
            state_update(dt);
            reduce_time_left(1);
            if (m_current_anim != -1) {
                sprite_rect(anim::source(m_current_anim));
            }
        }
    };
}