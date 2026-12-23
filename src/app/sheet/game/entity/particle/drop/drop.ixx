export module app.game.entity.particle.drop;
import app.config;
import app.game.camera;
import app.game.entity.particle;
import app.game.aabb;
import app.game.trait.aabb;
import core.console;
import core.rng;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class ParticleDrop : public Particle {        
        F32 m_wall_drop_on_level_y = 0.0F;

        Vec2F m_original_parent_position_on_level = {};
        Vec2F m_original_position_on_level = {};
    public:
        ParticleDrop() {            
            m_state = m_next_state = state::Type::idle;
        }
        const char* class_name() override { return "entity::ParticleDrop"; }

        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;

        void state_idle(cF32 dt)       override;
        void state_ledge(cF32 dt)      override;
        void state_dead(cF32 dt)       override;
        void state_wall_slide(cF32 dt) override;
        void state_sling(cF32 dt)      override;
    };
}