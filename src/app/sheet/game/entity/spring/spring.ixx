export module app.game.entity.spring;
import app.config;
import app.game.anim;
import app.game.entity;
import app.game.aabb;
import core.console;
import core.sound;
import core.types;

export namespace entity {
    class Spring : public Object {
    public:
        const char* class_name() override { return "entity::Spring"; }

        void collide_x(cAABBInfo our, cAABBInfo other) override {
            if (other.owner->state() == state::Type::carried) return;

            cVec2F our_UL = aabb::UL(our.id);
            cVec2F our_DR = aabb::DR(our.id);
            aabb::cName our_name = aabb::name(our.id);

            cVec2F other_UL = aabb::UL(other.id);
            cVec2F other_DR = aabb::DR(other.id);
            cVec2F other_velocity = other.owner->velocity() + other.owner->move_velocity();
            cType other_type = other.owner->type();

            switch (other_type) {
                case Type::brick:
                case Type::bug:
                case Type::frog:
                case Type::player: {
                    if (our_name == aabb::Name::down) {                        
                        return;
                    }
                    if (other_type == Type::bug and other.owner->parent()) return;
                    m_next_state = state::Type::dead;                    
                    break;
                }
                default: break;
            }
        }
        void collide_y(cAABBInfo our, cAABBInfo other) override {
            collide_x(our, other);
        }

        void state_dead(cF32 dt) override;
        void state_idle(cF32 dt) override;

        void update(cF32 dt) override {
            state_update(dt);
            reduce_time_left(1);
            if (m_current_anim != -1) {
                sprite_rect(anim::source(m_current_anim));
            }
        }
    };
}