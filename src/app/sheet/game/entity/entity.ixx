export module app.game.entity;
import core.console;
import core.trait.sound;
import core.trait.sprite;
import core.trait.transform;
import core.types;
import core.window;
import app.config;
import app.game.anim;
import app.game.camera;
import app.game.trait.aabb;
import app.game.trait.anim;
import app.game.config.health;
import app.game.trait.health;
import app.game.trait.state;
import std;

export namespace entity {    
    class Config {
        U16 m_time_to_be_alive     = U16_MAX,
            m_time_to_bounce       = 20,
            m_time_to_be_dead      = 0,
            m_time_to_remove_input = 1,
            m_time_to_have_enemies = 1000,
            m_time_to_hurt         = 10,
            m_time_to_interact     = 10,
            m_time_to_rise         = 10,
            m_time_to_spawn_sense  = 10,
            m_time_to_turn         = 10;
        F32 m_rotation_speed_limit = 1.0F,
            m_rotation_acc         = 0.0F,
            m_rotation_dec         = 0.0F,
            m_strength             = 1.0F,
            m_weight               = 1.0F;
        bool m_is_rotation_clockwise = false;

    public:
        U16 time_to_be_alive()     const { return m_time_to_be_alive;     } void time_to_be_alive(cU16 t)     { m_time_to_be_alive     = t; }
        U16 time_to_remove_input() const { return m_time_to_remove_input; } void time_to_remove_input(cU16 t) { m_time_to_remove_input = t; }
        U16 time_to_bounce()       const { return m_time_to_bounce;       } void time_to_bounce(cU16 t)       { m_time_to_bounce       = t; }
        U16 time_to_be_dead()      const { return m_time_to_be_dead;      } void time_to_be_dead(cU16 t)      { m_time_to_be_dead      = t; }
        U16 time_to_have_enemies() const { return m_time_to_have_enemies; } void time_to_have_enemies(cU16 t) { m_time_to_have_enemies = t; }
        U16 time_to_hurt()         const { return m_time_to_hurt;         } void time_to_hurt(cU16 t)         { m_time_to_hurt         = t; }
        U16 time_to_interact()     const { return m_time_to_interact;     } void time_to_interact(cU16 t)     { m_time_to_interact     = t; }
        U16 time_to_rise()         const { return m_time_to_rise;         } void time_to_rise(cU16 t)         { m_time_to_rise         = t; }
        U16 time_to_spawn_sense()  const { return m_time_to_spawn_sense;  } void time_to_spawn_sense(cU16 t)  { m_time_to_spawn_sense  = t; }
        U16 time_to_turn()         const { return m_time_to_turn;         } void time_to_turn(cU16 t)         { m_time_to_turn         = t; }

        F32 rotation_speed_limit() const { return m_rotation_speed_limit; } void rotation_speed_limit(cF32 l) { m_rotation_speed_limit = l; }
        F32 rotation_acc()         const { return m_rotation_acc;         } void rotation_acc(cF32 a)         { m_rotation_acc         = a; }
        F32 rotation_dec()         const { return m_rotation_dec;         } void rotation_dec(cF32 d)         { m_rotation_dec         = d; }

        bool is_rotation_clockwise() const { return m_is_rotation_clockwise; }  void is_rotation_clockwise(bool q) { m_is_rotation_clockwise = q; }

        F32 strength() const { return m_strength; } void strength(cF32 s) { m_strength = s; }
        F32 weight()   const { return m_weight;   } void weight(cF32 w)   { m_weight   = w; }
    };
    using cConfig = const Config;
    Config parse_config(const std::string& text);
}

static inline std::map<std::filesystem::path, entity::Config> s_parsed_configs;

export namespace entity {
    void add_parsed_config(const std::filesystem::path& path, cConfig config) {
        s_parsed_configs[path] = config;
    }
    bool is_parsed_config(const std::filesystem::path& path) {
        return s_parsed_configs.count(path);
    }
    void clear_parsed_configs() {
        console::log("entity::clear_parsed_configs() ", s_parsed_configs.size(), "\n");
        s_parsed_configs.clear();
    }
    Config get_parsed_config(const std::filesystem::path& path) {
        return s_parsed_configs.at(path);
    }

    using cObject = const Object;

    class Object : public transform::Trait,
                   public    sprite::Trait,                   
                   public      anim::Trait,
                   public    health::Trait,
                   public     sound::Trait,
                   public      aabb::Trait,
                   public     state::Trait {
    protected:
        Type m_type = Type::none;

        Object* m_parent        = nullptr,
              * m_near_object_L = nullptr,
              * m_near_object_R = nullptr,
              * m_near_object_D = nullptr;

        I32 m_parent_aabb = -1;
        
        std::list<Object*> m_children;
        std::list<Object*> m_inputs;
        std::list<Object*> m_roots;
        std::list<Object*> m_sensed;
        std::list<Object*> m_enemies;
        std::unordered_map<Type,     U8> m_time_left_colliding_with_type;
        std::unordered_map<Object*,  U8> m_time_left_colliding_with;
        std::unordered_map<Object*,  U8> m_time_left_to_remove_input;
        std::unordered_map<Object*, U16> m_time_left_having_enemy;
        
        U8 m_number              = 0,
           m_num_jumps           = 0,
           m_start_layer         = 0,
           m_time_left_colliding = 0;

        Config m_config{};

        U16 m_input_limit               =  U16_MAX,
            m_time_left_bouncing        =  0,
            m_time_left_alive           =  U16_MAX,
            m_time_left_blocked         =  0,
            m_time_left_dead            =  0,
            m_time_left_hurt            =  0,            
            m_time_left_interacting     =  0,
            m_time_left_rising          =  0,
            m_time_left_to_spawn_sense  =  0,
            m_time_left_to_react        =  0,
            m_time_left_turning         =  0;

        //size_t m_prev_num_inputs = 0;

        Vec2F m_direction           = { 0.0F, 0.0F }, m_start_direction = { 0.0F, 0.0F },
              m_sensed_offset       = { 0.0F, 0.0F },
              m_start_offset        = { 0.0F, 0.0F },
              m_start_sprite_offset = { 0.0F, 0.0F },
              m_force               = { 0.0F, 0.0F };
        
        F32 m_radians        = 0.0F,
            m_rotation_speed = 0.0F,
            m_swim_speed     = 0.0F,
            m_water_line_y   = 0.0F,
            m_weight         = 1.0F,
            m_strength       = 1.0F;

        bool m_is_first_update = true,
             m_is_near_wall_L  = false,
             m_is_near_wall_R  = false,
             m_is_on_ground    = false,
             m_is_on_slope     = false,
             m_is_powered      = false;

    public:
        Object* near_object_L() { return m_near_object_L; }
        Object* near_object_R() { return m_near_object_R; }
        Object* near_object_D() { return m_near_object_D; }

        Object* parent() const { return m_parent; } void parent(Object* p) { m_parent = p; }
        const std::list<Object*>& children() { return m_children; }
        size_t num_children() { return m_children.size(); }
        bool add_child(Object* object) {
            if (!object) return false;
            if (std::find(m_children.begin(), m_children.end(), object) != m_children.end()) {
                return false;
            }
            m_children.emplace_back(object);
            return true;
        }
        bool remove_child(Object* object) {
            if (std::find(m_children.begin(), m_children.end(), object) == m_children.end()) {
                console::error(class_name(), "::remove_child() not found\n");
                return false;
            }
            m_children.remove(object);
            return true;
        }
        virtual const char* class_name() { return "entity::Object"; }

        virtual ~Object();
        
        virtual bool load_config(const std::filesystem::path& path);
        
        virtual bool hurt(Object* culprit) { return false; }
        virtual void interact(Object* object) {}

        void reduce_time_left(cU8 t) {
            if (m_time_left_blocked          > t) m_time_left_blocked          -= t; else m_time_left_blocked          = 0;            
            if (m_time_left_bouncing         > t) m_time_left_bouncing         -= t; else m_time_left_bouncing         = 0;
            if (m_time_left_colliding        > t) m_time_left_colliding        -= t; else m_time_left_colliding        = 0;
            if (m_time_left_hurt             > t) m_time_left_hurt             -= t; else m_time_left_hurt             = 0;
            if (m_time_left_interacting      > t) m_time_left_interacting      -= t; else m_time_left_interacting      = 0;            
            if (m_time_left_turning          > t) m_time_left_turning          -= t; else m_time_left_turning          = 0;

            if (m_config.time_to_be_alive() != U16_MAX) {
                if (m_time_left_alive > t) {
                    m_time_left_alive -= t;
                } else {
                    m_time_left_alive = 0;                    
                }
            }
            
            if (m_time_left_alive == 0 and m_config.time_to_be_dead() != U16_MAX) {
                if (m_time_left_dead > t) {
                    m_time_left_dead -= t;
                }
                else {
                    m_time_left_dead = 0;
                }
                //if (m_time_left_dead == 0) {
                //    m_time_left_alive = m_config.time_to_be_alive();
                //}
            }

            for (auto& i : m_time_left_colliding_with_type) {
                if (i.second > t) i.second -= t;
                else              i.second = 0;
            }
            for (auto& i : m_time_left_colliding_with) {
                if (i.second > t) i.second -= t;
                else              i.second = 0;
            }
            for (auto& i : m_time_left_having_enemy) {
                if (i.second > t) {
                    i.second -= t;
                } else {
                    i.second = 0;
                    auto it = std::find(m_enemies.begin(), m_enemies.end(), i.first);
                    if (it != m_enemies.end() and *it) {
                        m_enemies.remove(*it);
                    }
                }
            }
            for (auto& i : m_time_left_to_remove_input) {
                if (i.second > t) {
                    i.second -= t;
                }
                else {
                    i.second = 0;                    
                    auto it = std::find(m_inputs.begin(), m_inputs.end(), i.first);
                    if (it != m_inputs.end() and *it) {
                        m_inputs.remove(*it);
                    }
                }
            }
        }

        virtual void update(cF32 dt = 1.0F) {
            if (m_time_left_alive == 0 and m_time_left_dead == 0) {
                m_time_left_alive = 1;
            }
            if (m_time_left_alive > 0) {
                //console::log("alive ", m_time_left_alive, "\n");
                if (m_current_anim != anim("idle")) {
                    anim::source_x(anim("idle"), anim::first_frame(anim("idle")));
                }
                m_current_anim = anim("idle");
            } else if (m_time_left_dead > 0) {
                //console::log("dead ", m_time_left_dead, "\n");
                if (m_current_anim != anim("dead")) {
                    anim::source_x(anim("dead"), anim::first_frame(anim("dead")));
                }
                m_current_anim = anim("dead");
            }
            state_update(dt);
            reduce_time_left(1);
            if (m_current_anim != -1) {
                sprite_rect(anim::source(m_current_anim));
            }
        }

        Config config() const { return m_config; }

        bool add_input(Object* object) {
            if (!object) return false;

            m_time_left_to_remove_input[object] = m_config.time_to_remove_input();

            if (m_inputs.size() >= m_input_limit or
                std::find(m_inputs.begin(), m_inputs.end(), object) != m_inputs.end()) {
                return false;
            }
            if (object->is_powered()) {
                m_is_powered = true;
            }
            //console::log(to_string(m_type), " add_input: ", to_string(object->type()), "\n");
            m_inputs.emplace_back(object);
            return true;
        }
        //Object* input(size_t i) { return i < m_inputs.size() ? m_inputs.at(i) : nullptr; }
        Object* input_front() { return m_inputs.front(); }
        Object* input_back() { return m_inputs.back(); }
        const std::list<Object*>& inputs() { return m_inputs; }
        size_t num_inputs()   { return m_inputs.size();   }
        void clear_inputs() { m_inputs.clear(); }

        bool add_inputs_from(Object* object) {
            if (!object) {
                console::log(class_name(), "::add_inputs_from() object is null\n");
                return false;
            }
            for (Object* input : object->inputs()) {
                add_input(input);
            }
            return true;
        }
        bool remove_input(Object* object) {
            if (std::find(m_inputs.begin(), m_inputs.end(), object) == m_inputs.end()) {
                return false;
            }
            m_inputs.remove(object);
            return true;
        }
        bool add_root(Object* object) {
            if (!object) return false;
            if (std::find(m_roots.begin(), m_roots.end(), object) != m_roots.end()) {
                return false;
            }
            m_roots.emplace_back(object);
            return true;
        }
        size_t num_roots() { return m_roots.size(); }

        bool add_sensed(Object* object) {            
            if (std::find(m_sensed.begin(), m_sensed.end(), object) != m_sensed.end()) {
                return false;
            }
            m_sensed.emplace_back(object);
            return true;
        }
        Vec2F sensed_position() const { return m_sensed_offset; } void sensed_position(cVec2F p) { m_sensed_offset = p; }

        void add_enemy(Object* object) {
            if (!object) return;

            m_time_left_having_enemy[object] = m_config.time_to_have_enemies();

            if (std::find(m_enemies.begin(), m_enemies.end(), object) != m_enemies.end()) {
                return;
            }
            //console::log(class_name(), "::add_enemy() ", to_string(o->type()), "\n");
            m_enemies.emplace_back(object);
        }
	    bool remove_enemy(Object* object) {
            if (std::find(m_enemies.begin(), m_enemies.end(), object) == m_enemies.end()) {
                return false;
            }
		    m_enemies.remove(object);
	    }
        bool is_enemy(Object* object) {
            return std::find(m_enemies.begin(), m_enemies.end(), object) != m_enemies.end();
        }
	    void clear_enemies() {	m_enemies.clear(); }	    
        size_t num_enemies() { return m_enemies.size(); }

        bool is_bouncing()       const { return m_time_left_bouncing > 0;       }
        bool is_blocked()        const { return m_time_left_blocked > 0;        }
        bool is_carried()        const { return m_state == state::Type::carried;}
        bool is_carrying()       const { return m_state == state::Type::carry;  }
        bool is_dead()           const { return m_time_left_alive == 0 and m_time_left_dead >= 0; }
        bool is_hurting()        const { return m_time_left_hurt > 0;           }
        bool is_near_wall_L()    const { return m_is_near_wall_L;               } void is_near_wall_L(bool q) { m_is_near_wall_L = q; } 
        bool is_near_wall_R()    const { return m_is_near_wall_R;               } void is_near_wall_R(bool q) { m_is_near_wall_R = q; }
        bool is_on_ground()      const { return m_is_on_ground;                 } void is_on_ground(bool q)   { m_is_on_ground   = q; }
        bool is_on_slope()       const { return m_is_on_slope;                  } void is_on_slope(bool q)    { m_is_on_slope    = q; }
        bool is_interacting()    const { return m_time_left_interacting > 0;    }
        bool is_powered()        const { return m_is_powered;                   } void is_powered(bool q)     { m_is_powered     = q; }
        bool is_tossed()         const { return m_state == state::Type::tossed; }
        bool is_reacting()       const { return m_time_left_to_react > 0;       }
        
        Type  type()   const { return m_type;   } void type(cType t)   { m_type = t;   }
        U8    number() const { return m_number; } void number(cU8 n)   { m_number = n; }
        
        Vec2F position_on_level() const { return camera::position + position(); }
        Vec2F start_position_on_level() const { return camera::position + start_position(); }

        F32 rotation_speed() const { return m_rotation_speed; }
        F32 radians() const { return m_radians; }  void radians(cF32 r) { m_radians = r; }
        F32 degrees() const { return m_radians * 180.0F / 3.1415926535F; }

        F32 strength() const { return m_strength; } void strength(cF32 s) { m_strength = s; }
        F32 weight()   const { return m_weight;   } void weight(cF32 w)   { m_weight   = w; }

        Vec2F direction() const { return m_direction; }    void direction(cVec2F d) { m_direction = d; }
        void  direction_x(cF32 x) { m_direction.x = x; }
        void  direction_y(cF32 y) { m_direction.y = y; }

        Vec2F start_direction() const { return m_start_direction; }    void start_direction(cVec2F d) { m_start_direction = d; }

        Vec2F force() const   { return m_force; }    void force(cVec2F f) { m_force = f; }
        void  force_x(cF32 x) { m_force.x = x; }
        void  force_y(cF32 y) { m_force.y = y; }

        Vec2F start_offset() const { return m_start_offset; } void start_offset(cVec2F offset) { m_start_offset = offset; }
        U8    start_layer()  const { return m_start_layer;  } void start_layer(cU8 layer)      { m_start_layer = layer;   }

        U8   time_left_colliding_with_type(cType type)        { return m_time_left_colliding_with_type[type]; }
        void time_left_colliding_with_type(cType type, cU8 t) { m_time_left_colliding_with_type[type] = t; }

        U8   time_left_colliding_with(Object* object)         { return m_time_left_colliding_with[object]; }
        void time_left_colliding_with(Object* object, cU8 t)  { m_time_left_colliding_with[object] = t; }

        U16 time_left_dead()   const { return m_time_left_dead;   } void time_left_dead(cU16 t)   { m_time_left_dead   = t; }
        U16 time_left_alive()  const { return m_time_left_alive;  } void time_left_alive(cU16 t)  { m_time_left_alive  = t; }
        //U16 time_to_be_dead()  const { return m_config.time_to_be_dead();  } void time_to_be_dead(cU16 t)  { m_config.time_to_be_dead(t); }
        //U16 time_to_be_alive() const { return m_config.time_to_be_alive(); } void time_to_be_alive(cU16 t) { m_config.time_to_be_alive(t); }

        U16 time_left_hurt()   const { return m_time_left_hurt;   } void time_left_hurt(cU16 t)   { m_time_left_hurt   = t; }        

        //U16 time_to_spawn_sense()   const { return m_config.time_to_spawn_sense();   } void time_to_spawn_sense(cU16 t)   { m_config.time_to_spawn_sense(t); }

        //U16 time_left_to_clear_inputs() const { return m_time_left_to_clear_inputs; } void time_left_to_clear_inputs(cU16 t) { m_time_left_to_clear_inputs = t; }

        U16 time_left_interacting() const { return m_time_left_interacting; } void time_left_interacting(cU16 t) { m_time_left_interacting = t; }
        
        U16 time_in_state()         const { return m_time_in_state;         } void time_in_state(cU16 t)         { m_time_in_state         = t; }


        U8 num_jumps() const { return m_num_jumps; }   void num_jumps(cU8 n) { m_num_jumps = n; }

        bool is_in_view() { return position().x + sprite_rect().w > 0.0F and position().x < app::config::extent().x and
                                   position().y + sprite_rect().h > 0.0F and position().y < app::config::extent().y; }

        bool is_start_in_view() { return start_position().x + sprite_rect().w > 0.0F and start_position().x < app::config::extent().x and
                                         start_position().y + sprite_rect().h > 0.0F and start_position().y < app::config::extent().y; }

        bool is_start_offset_in_view() { return camera::position.x < m_start_offset.x and camera::position.x + app::config::extent().x > m_start_offset.x; }

        //Vec2F sensed_position() const { return m_sensed_offset; } void sensed_position(cVec2F p) { m_sensed_offset = p; }

    };
}