export module app.game.entity.spawn_drop;
import app.game.camera;
import app.config;
import app.game.entity;
import app.game.particle_spawn;
import core.console;
import core.rng;
import core.input;
import core.types;

export namespace entity {
    class SpawnerDrop : public Object {
        U16 m_random_time     = 0;
        F32 m_random_offset_x = 0.0F;

        U16 m_timer = 0;
    public:
        const char* class_name() override { return "entity::SpawnerDrop"; }

        void update(cF32 dt) override {
            ++m_time_in_state;
            if (m_time_in_state > 10 + m_random_time/* or m_is_first_update*/) {

                Vec2F vel = { (input::mouse.x - app::config::extent().x / 2.0F) / 10.0F,
                              (input::mouse.y) / 10.0F };

                if (vel.y < 3.0F) {
                    vel.y = 3.0F;
                }

                //console::log(class_name(), "::update() vel: ", vel.x, " ", vel.y, "\n");

                //camera::position.x

                m_time_in_state = 0;
                m_random_time = rng::integer(0, 10);
                m_random_offset_x = (F32)rng::integer(-8, 8);
                particle::cType type = particle::Type::drop_rain;
                Vec2F offset = Vec2F{ -256.0F, m_is_first_update ? 0.0F : -camera::position.y - 16.0F };
                Vec2F pos = offset + 
                            start_offset() +
                            Vec2F{ 8.0F + m_random_offset_x - vel.x * 4.0F, -vel.y };

                //console::log(": ", camera::position.x, " ", start_offset().x, "\n");
                
                particle::spawn({ .parent = this,
                                  .type = type,
                                  .position = pos /*+ (m_is_first_update ? Vec2F{ 0.0F, 256.0F } : Vec2F{})*/,
                                  .velocity = vel,
                                  .state = state::Type::idle });
            }
            
            if (m_is_first_update) {
            //    ++m_timer;
            //    if (m_timer > 100) {
                    m_is_first_update = false;
            //    }
            }
        }
    };
}