export module app.game.entity.frog;
import app.config;
import app.game.anim;
import app.game.entity;
import app.game.aabb;
import app.game.health;
import app.game.particle_spawn;
import core.console;
import core.line;
import core.rng;
import core.sound;
import core.transform;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class Frog : public Object {
        I32 m_tounge_line = -1;

        Vec2F m_tounge_start,
              m_tounge_end;

        state::Type m_sensed_state;        
    public:
        //const char* class_name() override { return "entity::\033[0;32mFrog\033[0m"; }
        const char* class_name() override { return "entity::Frog"; }

        Frog() {            
            m_state = m_next_state = m_start_state = state::Type::idle;
            m_tounge_line = line::make(m_tounge_start, m_tounge_end);
            line::is_hidden(m_tounge_line, true);
        }
        ~Frog() {
            line::erase(m_tounge_line);
        }        
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;

        void state_blocked(cF32 dt) override;
        void state_dead(cF32 dt)    override;
        void state_dive(cF32 dt)    override;
        void state_heal(cF32 dt)    override;
        void state_hurt(cF32 dt)    override;
        void state_idle(cF32 dt)    override;
        void state_jump(cF32 dt)    override;
        void state_melee(cF32 dt)   override;
        void state_stunned(cF32 dt) override;
        void state_swim(cF32 dt)    override;

        bool hurt(Object* culprit) override {
            //if (m_time_left_hurt > 0) return false;
            m_time_left_hurt = m_config.time_to_hurt();

            if (!culprit or culprit->is_dead()) return false;

            m_time_left_until_next_state = 0;
            //m_time_left_in_next_state = 0;

            Vec2F add_to_position = { 0.0F, 0.0F };

            state::Type next_state = state::Type::hurt;

            console::log(class_name(), "::hurt() culprit: ", to_string(culprit->type()), "\n");

            F32 vel_factor = 1.0F;

            switch (culprit->type()) {
                case Type::brick:
                case Type::bug:
                case Type::bee: {
                    m_sensed.clear();
                    //m_sensed.emplace_back(culprit);

                    add_sensed(culprit);

                    add_enemy(culprit);
                    
                    cF32 amount = std::max(std::abs(culprit->velocity().x), std::abs(culprit->velocity().y)) * 3.0F;
                    
                    health_amount_add(-amount);

                    next_state = state::Type::stunned;
                    m_state = state::Type::idle;
                    m_time_to_be_in_state = (int)amount;
                    if (m_time_to_be_in_state < 40) m_time_to_be_in_state = 40;

                    if      (culprit->position().x < position().x + 8.0F) add_to_position.x =  4.0F;
                    else if (culprit->position().x + 8.0F > position().x) add_to_position.x = -4.0F;
                    if      (culprit->position().y < position().y + 8.0F) add_to_position.y =  4.0F;
                    else if (culprit->position().y + 8.0F > position().y) add_to_position.y = -4.0F;
                    break;
                }
                case Type::particle_brick: {
                    m_sensed.clear();
                    m_sensed.emplace_back(culprit);

                    cF32 amount = std::max(std::abs(culprit->velocity().x), std::abs(culprit->velocity().y)) / 16.0F;
                    health_amount_add(-amount);

                    next_state = state::Type::hurt;
                    break;
                }
                case Type::particle_down_thrust: {
                    if (m_state == state::Type::stunned or !m_is_on_ground) return false;

                    velocity_x(culprit->velocity().x * 0.7F);                    
                    velocity_y(-4.0F);

                    next_state = state::Type::stunned;

                    m_time_to_be_in_state = 100;

                    position_add_y(-2.0F);
                    break;
                }
                case Type::particle_melee: {                    
                    m_sensed.clear();
                    m_sensed.emplace_back(culprit->parent());
                    m_time_left_until_next_state = 0;
                    //m_time_left_in_next_state = 0;
                                        
                    health_amount_add(-8.0F);
                    
                    next_state = state::Type::hurt;
                    
                    //m_time_left_to_react += 10;

                    if      (culprit->position().x < position().x + 8.0F) add_to_position.x =  4.0F;
                    else if (culprit->position().x + 8.0F > position().x) add_to_position.x = -4.0F;
                    if      (culprit->position().y < position().y + 8.0F) add_to_position.y =  4.0F;
                    else if (culprit->position().y + 8.0F > position().y) add_to_position.y = -4.0F;
                    
                    break;
                }
                case Type::particle_rock: {
                    //m_time_left_hurt = 0;
                    if (culprit->parent()) {
                        add_enemy(culprit->parent());
                        console::log(class_name(), "::hurt() particle_rock parent: ", to_string(culprit->parent()->type()), "\n");
                    } else {
                        console::log(class_name(), "::hurt() parent is nullptr\n");
                    }
                    m_sensed.clear();
                    m_sensed.emplace_back(culprit->parent());

                    console::log(class_name(), "::hurt() rock velocity: ", culprit->velocity().x, " ", culprit->velocity().y, "\n");

                    next_state = state::Type::hurt;
                    health_amount_add(-8.0F);
                    break;
                }
                case Type::player: {
                    switch (culprit->state()) {
                        case state::Type::run:
                        case state::Type::shoot: {
                            //if (culprit->velocity().y >= 6.0F) {                        
                                next_state = state::Type::stunned;
                                m_state = state::Type::idle;
                                m_time_to_be_in_state = (int)culprit->velocity().y * 10;
                                if (m_time_to_be_in_state < 40) m_time_to_be_in_state = 40;
                                //console::log("Frog::hurt() m_time_to_be_in_state: ", m_time_to_be_in_state, "\n");

                                sound_position("bounce", { position().x - app::config::extent().x / 2.0F,
                                                           position().y - app::config::extent().y / 2.0F });
                                sound_play("bounce");

                                particle::spawn(this, particle::Type::hit, position(), {});

                                m_time_left_bouncing = 20;
                            //}
                            break;
                        } 
                        case state::Type::sling: {
                            m_sensed.clear();

                            sound_position("hit", { position().x - app::config::extent().x / 2.0F,
                                                    position().y - app::config::extent().y / 2.0F });
                            sound_play("hit");

                            health_amount_add(-64.0f);
                            //next_state = state::Type::stunned;
                            //m_time_to_be_in_state = 20;
                            break;
                        }
                    }
                    break;
                }
                case Type::train_saw: {
                    health::amount_add(m_health_id, -16.0f);
                    break;
                }
            }

            /*sound_position("hurt", { position().x - app::config::extent().x / 2.0F,
                                       position().y - app::config::extent().y / 2.0F });
            sound_play("hurt");*/
            

            if (!(culprit->type() == Type::player and culprit->state() == state::Type::sling)) {
                cVec2F vel_normal = Vec2F::normalize(culprit->velocity());
                if (health_amount() <= 0.0F) {
                    vel_factor = 4.0F;
                }
                velocity(vel_normal * vel_factor);
            }

            if (health_amount() <= 0.0F) {
                max_velocity({ 10.0F, 10.0F });
                //velocity(culprit->velocity() * 1.0F);
                m_next_state = state::Type::dead;
                return true;
            }
            position_add(add_to_position);

            if (m_state != state::Type::swim) {
                m_next_state = next_state;
            }
            return true;
        }
        void update(cF32 dt) override {
            if (m_is_first_update) {
                m_is_first_update = false;
                //sprite_is_leftward(rng::integer(0, 1) ? true : false);
            }

            if (velocity().x < -0.5F) {
                sprite_is_leftward(true);
            } else if (velocity().x > 0.5F) {
                sprite_is_leftward(false);
            }

            m_tounge_start = position() + Vec2F{ 6.0F + (sprite_is_leftward() ? 0.0F : 8.0F), 8.0F };
            
            state_update(dt);

            reduce_time_left(1);

            sprite_rect(anim::source(m_current_anim));

            health_layer(m_start_layer);

            m_force.y = m_weight;
            
            // squeeze sprite and aabb when bounced on
            if (m_time_left_bouncing > 0) {
                if (m_time_left_bouncing == 1) {
                    sprite_scale({ 1.0F, 1.0F });
                    sprite_origin(sprite_start_origin());
                } else {
                    RectF body_rect = aabb_start_rect(aabb::Name::body);
                    RectF bone_rect = aabb_start_rect(aabb::Name::bone);
                    
                    body_rect.h = aabb_start_rect(aabb::Name::body).h - m_time_left_bouncing / 8.0F;
                    bone_rect.h = body_rect.h;
                    aabb_rect(aabb::Name::body, body_rect);
                    aabb_rect(aabb::Name::bone, bone_rect);
                    sprite_scale(Vec2F{ 1.0F + m_time_left_bouncing / 64.0F, 1.0F - m_time_left_bouncing / 64.0F });
                    sprite_origin({ sprite_start_origin().x, sprite_start_origin().y + m_time_left_bouncing / 8.0F });
                }
                return;
            }
            
            if (m_inputs.empty()) {
                aabb_rect(aabb::Name::body, aabb_start_rect(aabb::Name::body));
                aabb_rect(aabb::Name::bone, aabb_start_rect(aabb::Name::bone));

                sprite_scale(Vec2F{ 1.0F, 1.0F });                
                sprite_origin(sprite_start_origin());
                return;
            }
            
            // flatten sprite and aabb by input force
            for (auto& i : m_inputs) {
                if (i) m_force.y += i->force().y;                
            }
            RectF body_rect = aabb_start_rect(aabb::Name::body);
            RectF bone_rect = aabb_start_rect(aabb::Name::bone);

            cI32 h_add = 1 - (int)(m_force.y * 1.0F);
            body_rect.h = aabb_start_rect(aabb::Name::body).h + h_add;
            bone_rect.h = body_rect.h;

            aabb_rect(aabb::Name::body, body_rect);
            aabb_rect(aabb::Name::bone, bone_rect);

            sprite_scale(Vec2F{ 1.0F + m_force.y / 32.0F, 1.0F - m_force.y / 32.0F });            
            sprite_origin({ sprite_start_origin().x, sprite_start_origin().y + h_add });
        }
    };
}