export module app.game.particle_spawn;
import core.console;
import app.game.entity;
import app.game.entity.particle;
import app.game.entity.particle.brick;
import app.game.entity.particle.bubble;
import app.game.entity.particle.down_thrust;
import app.game.entity.particle.health;
import app.game.entity.particle.interact;
import app.game.entity.particle.melee;
import app.game.entity.particle.sense;
import app.game.entity.particle.pebble;
import app.game.entity.particle.rock;
import app.game.entity.particle.drop;
import core.sprite;
import core.transform;
import core.types;
import core.window;
import std;

export namespace particle {
    struct Info {
        entity::Object* parent      = nullptr;
        particle::Type  type        = particle::Type::none;
        Vec2F           position    = { 0.0F, 0.0F },
                        velocity    = { 0.0F, 0.0F };
        state::Type     state       = state::Type::none;
        bool            is_leftward = false;
    };
    using cInfo = const Info;
}

std::vector<particle::Info>  s_to_spawn;
std::list<entity::Particle*> s_particle_entities;

export namespace particle {
    //void draw(std::unique_ptr<Window>& window, cU8 layer) {
    //    for (auto& i : s_particle_entities) {
    //        if (i and i->start_layer() == layer and !i->is_to_erase()) {
    //            i->draw(window);
    //        }
    //    }
    //}
    //void draw_aabb(std::unique_ptr<Window>& window, cU8 layer) {
    //    for (auto& i : s_particle_entities) {
    //        if (i and i->start_layer() == layer and !i->is_to_erase()) {
    //            i->draw_aabb(window);                
    //        }
    //    }
    //}
    void clear() {
        s_to_spawn.clear();
        for (auto it = s_particle_entities.begin(); it != s_particle_entities.end(); ++it) {
            if (*it) delete (*it);
        }
        s_particle_entities.clear();
    }
    void spawn(cInfo to_spawn) {
        s_to_spawn.emplace_back(to_spawn);
    }
    void spawn(entity::Object* parent, particle::cType type, cVec2F position, cVec2F velocity, state::cType state = state::Type::none, bool is_leftward = false) {
        spawn(cInfo{ .parent      = parent,
                     .type        = type,
                     .position    = position,
                     .velocity    = velocity,
                     .state       = state,
                     .is_leftward = is_leftward });
    }
    void spawn_fan(entity::Object* parent, cF32 start_angle, cF32 end_angle, cU8 num, particle::cType type, cVec2F position, cVec2F velocity, cVec2F speed, state::cType state = state::Type::none) {
        cF32 end_angle_adjusted = start_angle > end_angle ? (end_angle + 360.0F) : end_angle;        
        cF32 end_radian = end_angle_adjusted * (std::numbers::pi / 180.0F);
        cF32 start_radian = start_angle * (std::numbers::pi / 180.0F);
        cF32 radian_range = end_radian - start_radian;
        cF32 radians_to_add = (radian_range / num);
        F32 radians = start_radian + radians_to_add / 2.0F;
        for (U8 i = 0; i < num; ++i) {
            spawn({ .parent   = parent,
                    .type     = type,
                    .position = position,
                    .velocity = velocity + Vec2F{ std::cosf(radians), std::sinf(radians) } * speed,
                    .state    = state });
            radians += radians_to_add;
        }
    }
    void spawn_fan(entity::Object* parent, cF32 start_angle, cF32 end_angle, cU8 num, particle::cType type, cVec2F position, cVec2F velocity, cF32 speed, state::cType state = state::Type::none) {
        spawn_fan(parent, start_angle, end_angle, num, type, position, velocity, Vec2F{ speed,speed }, state);
    }

    void splash_water(entity::Object* parent, cVec2F position, cVec2F velocity, cF32 speed) {
        spawn_fan(parent,
                  205.0F, 335.0F, 14,
                  particle::Type::drop_water, position + Vec2F{ 0.0F, -4.0F },
                  Vec2F{ velocity.x * 0.9F, -std::abs(velocity.y * 0.1F) },
                  speed + 0.4F,
                  state::Type::idle);

        spawn_fan(parent,
                  205.0F, 335.0F, 13,
                  particle::Type::drop_water, position + Vec2F{ 0.0F, -3.0F },
                  Vec2F{ velocity.x * 0.9F, -std::abs(velocity.y * 0.1F) },
                  speed + 0.3F,
                  state::Type::idle);

        spawn_fan(parent,
                  215.0F, 325.0F, 12,
                  particle::Type::drop_water, position + Vec2F{ 0.0F, -2.0F },
                  Vec2F{ velocity.x * 0.9F, -std::abs(velocity.y * 0.1F) },
                  speed + 0.2F,
                  state::Type::idle);

        spawn_fan(parent,
                  225.0F, 315.0F, 10,
                  particle::Type::drop_water, position + Vec2F{ 0.0F, -1.0F },
                  Vec2F{ velocity.x * 0.9F, -std::abs(velocity.y * 0.1F) },
                  speed + 0.1F,
                  state::Type::idle);

        spawn_fan(parent,
                  225.0F, 315.0F, 9,
                  particle::Type::drop_water, position + Vec2F{ 0.0F, 0.0F },
                  Vec2F{ velocity.x * 0.9F, -std::abs(velocity.y * 0.1F) },
                  speed + 0.0F,
                  state::Type::idle);
    }

    void update(cF32 dt) {        
        std::for_each(/*std::execution::par_unseq, */s_particle_entities.begin(), s_particle_entities.end(),
            [dt](auto& p) {
                if (p) p->update(dt);
            }
        );
    }
    void check_to_erase(cRectF edges) {
        for (auto it = s_particle_entities.begin(); it != s_particle_entities.end();) {
            if (!*it) continue;
            if ((*it)->is_to_erase() or 
                (*it)->time_in_state() > 50 and
                (
                (*it)->position_on_level().x - 16.0F < edges.x or (*it)->position_on_level().x > edges.w or
                (*it)->position_on_level().y > edges.h)
                ) {
                delete (*it);
                it = s_particle_entities.erase(it);
            } else {
                ++it;
            }
        }
    }
    void check_to_spawn() {
        //console::log("particles: ", s_particle_entities.size(), "\n");

        for (auto& to_spawn : s_to_spawn) {
            if (!to_spawn.parent) {
                console::warning("particle::check_to_spawn() particle with no parent\n");
                continue;
            }
            if (to_spawn.type == Type::none) {
                console::warning("particle::check_to_spawn() particle with no type\n");
                continue;
            }

            Vec2F position    = to_spawn.position;
            Vec2F velocity    = to_spawn.velocity;
            state::Type state = to_spawn.state;

            switch (to_spawn.type) {
                case Type::bubble: {
                    console::log("spawn bubble\n");
                    s_particle_entities.emplace_back(new entity::ParticleBubble);
                    s_particle_entities.back()->load_config("res/entity/particle/bubble.cfg");
                    //m_entities.back()->direction({ (F32)random::number(0, 1), 0.0F });
                    break;
                }
                case Type::health: {
                    s_particle_entities.emplace_back(new entity::ParticleHealth);
                    s_particle_entities.back()->load_config("res/entity/particle/health.cfg");
                    break;
                }
                case Type::hit: {
                    s_particle_entities.emplace_back(new entity::Particle);
                    s_particle_entities.back()->load_config("res/entity/particle/hit.cfg");
                    velocity = {};
                    s_particle_entities.back()->start_layer(NUM_VISIBLE_LAYERS - 1);
                    //console::log("\nSPAWN HIT ", (int)s_particle_entities.back()->start_layer(), "\n\n");
                    break;
                }
                case Type::interact: {
                    s_particle_entities.emplace_back(new entity::ParticleInteract);
                    s_particle_entities.back()->load_config("res/entity/particle/interact_" + entity::to_string(to_spawn.parent->type()) + ".cfg");
                    break;
                }
                case Type::melee: {
                    s_particle_entities.emplace_back(new entity::ParticleMelee);
                    s_particle_entities.back()->load_config("res/entity/particle/melee_" + entity::to_string(to_spawn.parent->type()) + ".cfg");
                    //console::log("time left dead: ", s_particle_entities.back()->time_left_dead(), "\n");
                    console::log("particle::check_to_spawn Melee velocity: ", velocity.x, " ", velocity.y, "\n");
                    break;
                }
                case Type::sense: {
                    //console::log("spawn sense ", "res/entity/particle/sense_" + entity::to_string(to_spawn.parent->type()) + ".cfg", "\n");
                    s_particle_entities.emplace_back(new entity::ParticleSense);
                    s_particle_entities.back()->load_config("res/entity/particle/sense_" + entity::to_string(to_spawn.parent->type()) + ".cfg");
                    s_particle_entities.back()->start_layer(NUM_VISIBLE_LAYERS - 1);                    
                    break;
                }
                case Type::rock: {
                    s_particle_entities.emplace_back(new entity::ParticleRock);
                    s_particle_entities.back()->load_config("res/entity/particle/rock_" + entity::to_string(to_spawn.parent->type()) + ".cfg");
                    break;
                }
                default: {
                    switch (to_spawn.type) {
                        case Type::brick:       s_particle_entities.emplace_back(new entity::ParticleBrick);      break;
                        case Type::down_thrust: s_particle_entities.emplace_back(new entity::ParticleDownThrust); break;
                        case Type::drop_blood:
                        case Type::drop_hemolymph:
                        case Type::drop_rain:
                        case Type::drop_water: {
                            entity::Type entity_type;
                            switch (to_spawn.type) {
                                case Type::drop_blood:     entity_type = entity::Type::particle_drop_blood;     break;
                                case Type::drop_hemolymph: entity_type = entity::Type::particle_drop_hemolymph; break;
                                case Type::drop_rain:      entity_type = entity::Type::particle_drop_rain;      break;
                                case Type::drop_water:     entity_type = entity::Type::particle_drop_water;     break;
                            }
                            s_particle_entities.emplace_back(new entity::ParticleDrop);
                            s_particle_entities.back()->type(entity_type);                            
                            break;
                        }
                        case Type::pebble:      s_particle_entities.emplace_back(new entity::ParticlePebble);     break;
                        default:                s_particle_entities.emplace_back(new entity::Particle);           break;                        
                    }
                    if (s_particle_entities.back()) {
                        s_particle_entities.back()->load_config("res/entity/particle/" + particle::to_string(to_spawn.type) + ".cfg");
                    }
                    break;
                }
            }
            if (!s_particle_entities.back()) break;

            if (s_particle_entities.back()->transform() != -1) {
                transform::position(s_particle_entities.back()->transform(), position);
                transform::velocity(s_particle_entities.back()->transform(), velocity);
                transform::start_velocity(s_particle_entities.back()->transform(), velocity);
            }

            if (to_spawn.parent) {
                s_particle_entities.back()->parent(to_spawn.parent);
                sprite::layer(s_particle_entities.back()->sprite(), NUM_VISIBLE_LAYERS - 1);
                s_particle_entities.back()->start_layer(NUM_VISIBLE_LAYERS - 1);

                if (to_spawn.parent->prev_state() == state::Type::swim) {
                    s_particle_entities.back()->acceleration(to_spawn.parent->acceleration());
                    s_particle_entities.back()->max_velocity(to_spawn.parent->max_velocity());
                }
            }

            s_particle_entities.back()->sprite_is_leftward(to_spawn.is_leftward);
            s_particle_entities.back()->next_state(state);            

            //s_particle_entities.back()->update(1.0F);
        }
        s_to_spawn.clear();
    }    
}