export module app.game.entity.brick;
import app.game.aabb;
import app.config;
import app.game.anim;
import app.game.camera;
import app.game.entity;
import app.game.particle_spawn;
import core.console;
import core.sound;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class Brick : public Object {
        Vec2F m_break_velocity = { 6.0F, 6.0F };

        Vec2F m_original_object_D_position_on_level = {};

        Vec2F m_melee_offset = { 0.0F, 0.0F };
    public:
        Brick() {            
            m_state = m_next_state = m_start_state = state::Type::idle;
        }
        //const char* class_name() override { return "entity::\033[0;60mBrick\033[0m"; }
        const char* class_name() override { return "entity::Brick"; }

        bool hurt(Object* culprit) override {
            if (!culprit or is_hurting() or is_dead()) return false;

            m_time_left_hurt = m_config.time_to_hurt();
            //console::log(class_name(), "::hurt() time to hurt: ", m_time_left_hurt, "\n");

            //console::log(class_name(), "::hurt() culprit: ", to_string(culprit->type()), "\n");
            
            //if (m_current_anim == anim("hurt") or culprit->velocity().y > 4.0F) {
                //m_next_state = state::Type::dead;
            //} else {
                //reset_anim(anim("hurt"));
                //m_break_velocity = { 1.5F, 1.5F };
            //}
            cVec2F vel_diff = velocity() - culprit->velocity();

            //console::log(class_name(), "::hurt() vel diff: ", vel_diff.x, " ", vel_diff.y, "\n");
            console::log(class_name(), "::hurt() culprit: ", to_string(culprit->type()), "\n");

            cVec2F sound_pos = { position().x - app::config::extent().x / 2.0F,
                                 position().y - app::config::extent().y / 2.0F };
            bool is_to_play_block_sound = false,
                 is_to_play_hit_sound   = false,
                 is_to_play_dead_sound  = false;
            switch (culprit->type()) {
                case Type::brick:
                case Type::bug: {
                    is_to_play_hit_sound = true;
                    break;
                }
                case Type::particle_melee: {
                    velocity({ culprit->velocity().x * 0.5F, culprit->velocity().y * 0.5F - 1.0F });
                    //position_add_y(-4.0F);
                    m_near_object_D = nullptr;
                    if (!culprit->parent()) {
                        console::log(class_name(), "hurt() culprit parent: NULL\n\n");
                    }
                    if (culprit->parent() and culprit->parent()->type() == Type::frog) {
                        is_to_play_hit_sound = true;
                        m_next_state = state::Type::dead;
                    }
                    break;
                }
                case Type::particle_rock: {            
                    break;
                }
                case Type::bee: {
                    is_to_play_hit_sound = true;
                    break;
                }
                case Type::frog:
                case Type::player: {
                    is_to_play_hit_sound = true;
                    m_next_state = state::Type::dead;
                    break;
                }
                default: {
                    //if (std::abs(velocity().x - culprit->velocity().x) > m_break_velocity.x or
                    //    std::abs(velocity().y - culprit->velocity().y) > m_break_velocity.y) {
                    //    is_to_play_block_sound = true;
                    //}

                    //anim_source_x(anim_source().x )

                    
                    break;
                }
            }

            
            //cVec2F vel_diff = velocity() - culprit->velocity();
            //cF32 max_vel = std::max(std::abs(vel_diff.x), std::abs(vel_diff.y));                
            //if      (max_vel > 3.0F) sprite_rect_x(sprite_rect().x + 48.0F);
            //else if (max_vel > 2.0F) sprite_rect_x(sprite_rect().x + 32.0F);
            //else                     sprite_rect_x(sprite_rect().x + 16.0F);
            //console::log(class_name(), "::hurt() max_vel: ", max_vel, "\n");

            


            if (is_to_play_block_sound) {
                sound_volume("block", std::max(std::abs(velocity().x), std::abs(velocity().y)) * 8.0F);
                sound_position("block", sound_pos);
                sound_play("block");

                console::log(class_name(), "::hurt() block volume: ", sound_volume("block"), "\n");

                sprite_rect_x(sprite_rect().x + 16.0F);
                //console::log(class_name(), "::hurt() sprite rect x: ", sprite_rect().x, "\n");
                if (sprite_rect().x > 48.0F) {
                    sprite_rect_x(0.0F);
                    m_next_state = state::Type::dead;
                    is_to_play_dead_sound = true;
                }

            }
            if (is_to_play_hit_sound) {
                sound_position("hit", sound_pos);
                sound_play("hit");
            }
            if (is_to_play_dead_sound) {
                sound_position("dead", sound_pos);
                sound_play("dead");
            }
            return true;
        }
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;

        void state_carried(cF32 dt) override;
        void state_dead(cF32 dt)    override;
        void state_idle(cF32 dt)    override;
        void state_swim(cF32 dt)    override;
        void state_tossed(cF32 dt)  override;

        void update(cF32 dt) override {            
            if (m_is_first_update) {
                m_is_first_update = false;
                reset_anim("idle");
            }
            
            //console::log("state: ", entity::to_string(m_state), " ", m_is_on_ground, "\n");

            if (m_next_state != m_state) {
                m_prev_state = m_state;
                m_state = m_next_state;
                m_is_first_state_update = true;
            }

            state_update(dt);

            reduce_time_left(1);

            if (velocity().y < 0.0F) {
                m_near_object_D = nullptr;
            }

            if (velocity().x < 0.0F) {
                m_is_near_wall_R = false;
                m_near_object_R = nullptr;
            }
            if (velocity().x > 0.0F) {
                m_is_near_wall_L = false;
                m_near_object_L = nullptr;
            }

            if (m_near_object_L) {
                cF32 near_up_y = (is_level_geometry(m_near_object_L->type()) ? m_near_object_L->start_offset().y : m_near_object_L->position().y);
                cF32 near_down_y = near_up_y + aabb::rect(aabb(aabb::Name::body)).h;
                //console::log(class_name(), "::update() near L: ", to_string(m_near_object_L->type()), " y: ", near_up_y, "\n");

                if (position().y + aabb::rect(aabb(aabb::Name::body)).h < near_up_y or
                    position().y > near_down_y) {
                    m_near_object_L = nullptr;
                    m_is_near_wall_L = false;
                }
            }
            if (m_near_object_R) {
                cF32 near_up_y = (is_level_geometry(m_near_object_R->type()) ? m_near_object_R->start_offset().y : m_near_object_R->position().y);
                cF32 near_down_y = near_up_y + aabb::rect(aabb(aabb::Name::body)).h;
                //console::log(class_name(), "::update() near R: ", to_string(m_near_object_R->type()), " y: ", near_up_y, "\n");

                if (position().y + aabb::rect(aabb(aabb::Name::body)).h < near_up_y or
                    position().y > near_down_y) {
                    m_near_object_R = nullptr;
                    m_is_near_wall_R = false;
                }
            }
            
            if (!m_is_on_slope and (velocity().y < 0.0F or velocity().y > acceleration().y)) {
                m_is_on_ground = false;
            }
            //m_weight = m_config.weight();
            if (m_inputs.empty()) return;
            
            m_force.y = m_weight;
            for (auto& i : m_inputs) {
                if (i) m_force.y += i->weight();
            }

                //console::log(class_name(), " inputs: ", m_inputs.size(), "\n");
            //++m_time_in_state;
            //if (m_time_in_state > 2) {
                //m_time_in_state = 0;
                //m_inputs.clear();
                //m_weight = m_start_weight;
            //}
        }
    };
}