export module app.game.entity.particle.down_thrust;
import app.game.camera;
import core.console;
import app.game.entity;
import app.game.entity.particle;
import app.game.aabb;
//import app.game.particle_spawn;
import core.sound;

export namespace entity {
    class ParticleDownThrust : public Particle {
    public:
        ParticleDownThrust() {
            m_type = Type::particle_down_thrust;
            m_time_left_dead = 0;
        }
        const char* class_name() override { return "entity::ParticleDownThrust"; }
        void state_dead(cF32 dt) override;

        void collide_x(aabb::cInfo our, aabb::cInfo other) override;
        void collide_y(aabb::cInfo our, aabb::cInfo other) override;
    };
}