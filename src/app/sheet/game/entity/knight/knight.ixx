export module app.game.entity.knight;
import app.game.anim;
import app.game.aabb;
import app.game.entity;
import core.console;
import core.types;
import std;

export namespace entity {
    class Knight : public Object {
    public:
        const char* class_name() override { return "entity::Knight"; }

        void collide_x(cAABBInfo our, cAABBInfo other) override {
        };
        void collide_y(cAABBInfo our, cAABBInfo other) override;

        void state_dead(cF32 dt) override {};
        void state_idle(cF32 dt) override {};

        void update(cF32 dt) override {            
            state_update(dt);
            reduce_time_left(1);
            if (m_current_anim != -1) {
                sprite_rect(anim::source(m_current_anim));
            }
        }
    };
}