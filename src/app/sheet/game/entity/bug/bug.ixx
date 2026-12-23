export module app.game.entity.bug;
import app.config;
import app.game.anim;
import app.game.entity;
import app.game.aabb;
import app.game.health;
import app.game.particle_spawn;
import core.console;
import core.sound;
import core.transform;
import core.rng;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class Bug : public Object {        
        Vec2F m_melee_offset = { 0.0F, 0.0F };
    public:
        Bug() {
            m_state = m_next_state = m_start_state = state::Type::walk;            
        }
        const char* class_name() override { return "entity::Bug"; }
        bool hurt(entity::Object* culprit) override {
            if (!culprit or is_hurting() or is_dead()) return false;
            
            m_time_left_hurt = m_config.time_to_hurt();

            Vec2F add_to_position = { 0.0F, 0.0F };

            F32 vel_factor = 1.0F;

            /*if (m_state == state::Type::upended or m_state == state::Type::bounce) {
                switch (culprit->type()) {
                    case Type::brick:
                    case Type::player: {
                        console::log("entity::Bug::hurt player vel y: ", culprit->velocity().y, "\n");
                        sound_position("bounce", { position().x - app::config::extent().x / 2.0F,
                                                   position().y - app::config::extent().y / 2.0F });
                        sound_play("bounce");
                        return true;
                    }
                }
            }*/
            //m_state = state::Type::upended;
            m_next_state = state::Type::hurt;
            
            bool is_to_play_bounce = false,
                 is_to_play_hit    = false;

            switch (culprit->type()) {
                case Type::brick:
                case Type::bug: {
                    is_to_play_hit = true;

                    console::log(class_name(), "::hurt() culprit: ", to_string(culprit->type()), "\n");
                    //cF32 amount = -std::abs(velocity().x) * 4.0F;                    
                    //health_amount_add(amount > -4.0F ? -4.0F : amount);
                    //m_next_state = health_amount() > 0.0F ? state::Type::hurt : state::Type::dead;
                    m_next_state = state::Type::hurt;

                    if      (culprit->position().x < position().x + 8.0F) add_to_position.x =  4.0F;
                    else if (culprit->position().x + 8.0F > position().x) add_to_position.x = -4.0F;
                    if      (culprit->position().y < position().y + 8.0F) add_to_position.y =  4.0F;
                    else if (culprit->position().y + 8.0F > position().y) add_to_position.y = -4.0F;
                    break;
                }
                case Type::particle_melee: {
                    velocity_x(culprit->velocity().x * 0.1F + velocity().x * 0.5F);
                    velocity_y(-1.0F);
                    position_add_y(-2.0F);
                    health_amount_add(-16.0f);

                    if      (culprit->position().x < position().x + 8.0F) add_to_position.x =  2.0F;
                    else if (culprit->position().x + 8.0F > position().x) add_to_position.x = -2.0F;
                    if      (culprit->position().y < position().y + 8.0F) add_to_position.y =  2.0F;
                    else if (culprit->position().y + 8.0F > position().y) add_to_position.y = -2.0F;
                    break;
                }
                case Type::particle_rock: {
                    if (culprit->parent()) {
                        console::log(class_name(), "::hurt() particle_rock parent: ", to_string(culprit->parent()->type()), "\n");
                    } else {
                        console::log(class_name(), "::hurt() parent is nullptr\n");
                    }
                    m_sensed.clear();
                    m_sensed.emplace_back(culprit->parent());
                    m_next_state = state::Type::hurt;
                    health_amount_add(-16.0F);
                    break;
                }
                case Type::player: {
                    console::log("entity::Bug::hurt player vel y: ", culprit->velocity().y, "\n");
                    is_to_play_bounce = true;
                    break;
                }
                default: {
                    health_amount_add(-2.0F);
                    is_to_play_hit = true;
                    break;
                }
            }
            position_add(add_to_position);

            if (health_amount() <= 0.0F) {
                vel_factor = 4.0F;
                max_velocity({ 10.0F, 10.0F });
                cVec2F vel_normal = Vec2F::normalize(culprit->velocity());
                velocity(vel_normal * vel_factor);
                m_time_left_until_next_state = 0;
                m_next_state = state::Type::dead;
            }

            if (is_to_play_hit) {
                sound_position("hit", { position().x - app::config::extent().x / 2.0F,
                                        position().y - app::config::extent().y / 2.0F });
                sound_play("hit");
            }
            if (is_to_play_bounce) {
                sound_position("bounce", { position().x - app::config::extent().x / 2.0F,
                                           position().y - app::config::extent().y / 2.0F });
                sound_play("bounce");
            }

            return true;
        }

        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;

        void state_bounce(cF32 dt)  override;
        void state_carried(cF32 dt) override;
        void state_dead(cF32 dt)    override;
        void state_dive(cF32 dt)    override;
        void state_hurt(cF32 dt)    override;
        void state_swim(cF32 dt)    override;
        void state_tossed(cF32 dt)  override;
        void state_upended(cF32 dt) override;
        void state_walk(cF32 dt)    override;

        void update(cF32 dt) override {            
            if (m_is_first_update) {
                m_is_first_update = false;
            }
            if (!m_is_on_slope and (velocity().y < 0.0F or velocity().y > acceleration().y)) {
                m_is_on_ground = false;
                m_near_object_D = nullptr;
            }
            if (m_state == state::Type::upended) {
                //console::log("entity::Bug::update is_near_wall: ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");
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
                cF32 near_up_y   = (is_level_geometry(m_near_object_L->type()) ? m_near_object_L->start_offset().y : m_near_object_L->position().y);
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
            
            //console::log("state: ", entity::to_string(m_state), " ", m_is_on_ground, "\n");

            //console::log("entity::Bug::update() ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");

            if (!is_dead()) {
                velocity_add_y(acceleration().y);
            }
            else {
                //console::log(class_name(), ":update() dead\n");
            }

            //console::log(class_name(), "::update() state: ", to_string(m_state), "\n");

            state_update(dt);
            reduce_time_left(1);

            sprite_rect(anim::source(m_current_anim));

            //if (health_amount() <= 0.0F) {
            //    m_next_state = state::Type::dead;
            //}
            health_layer(m_start_layer);

            m_force.y = m_weight;
            for (auto& i : m_inputs) {
                if (i) m_force.y += i->weight();
            }
        }
    };
}