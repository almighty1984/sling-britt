export module core.sheet;
import core.console;
import core.trait.input;
import core.types;
import core.window;
import std;

export namespace sheet {
    std::filesystem::path tile_set_texture_path(cU8 tile_set_number) { return "res/texture/set_" + std::to_string((int)tile_set_number) + ".png"; }

    class Object : public input::Trait {
    protected:
        U16 m_timer = 0;

        Type m_type = Type::none,
             m_prev = Type::none,
             m_to   = Type::none,
             m_from = Type::none;

        std::set<U8> m_visible_layers;

        start::Info m_start_info = { start::Type::center, 0 };

        RectU m_view = { 0, 0, 320, 240 };

        start::Type m_next_level = start::Type::center;

        bool m_is_to_transition          = false,
             m_is_to_draw_aabb           = false,
             //m_is_drawing_collision_grid = false,
             m_is_to_change_view         = false,
             m_is_to_save_game           = false;

        U16 m_time_left_unlocked =    0,
            m_time_to_unlock     =  100;

        static inline bool s_is_console_down = false;
    public:
        virtual const char* class_name() { return "sheet::Object"; }

        bool is_to_draw_aabb()           const { return m_is_to_draw_aabb;           } void is_to_draw_aabb(bool q)           { m_is_to_draw_aabb           = q; }
        //bool is_drawing_collision_grid() const { return m_is_drawing_collision_grid; } void is_drawing_collision_grid(bool q) { m_is_drawing_collision_grid = q; }
        bool is_to_change_view()         const { return m_is_to_change_view;         } void is_to_change_view(bool q)         { m_is_to_change_view         = q; }
        bool is_to_save_game()           const { return m_is_to_save_game;           } void is_to_save_game(bool q)           { m_is_to_save_game           = q; }

        virtual std::filesystem::path level_path_to_save() { return {}; }
        virtual ~Object() {
            //input::erase(m_input);
            m_visible_layers.clear();
        }
        virtual void update(cF32 dt) {}
        virtual void update_unlocked(cF32 dt) {}

        std::set<U8>& get_visible_layers() { return m_visible_layers; }
        
        Type type() const { return m_type; } void type(cType t) { m_type = t; }
        Type prev() const { return m_prev; } void prev(cType t) { m_prev = t; }
        Type to()   const { return m_to;   } void to(cType t)   { m_to   = t; }
        Type from() const { return m_from; } void from(cType t) { m_from = t; }

        void transition(cType from, cType to) {
            m_from = from;
            m_to = to;
            m_is_to_transition = true;
        }

        bool is_to_transition() const { return m_is_to_transition; } void is_to_transition(bool q) { m_is_to_transition = q; }
        
        RectU view() const { return m_view; } void view(cRectU v) { m_view = v; }

        //start::cType next_level() const { return m_next_level; } void next_level(start::cType n) { m_next_level = n; }
        start::Info start_info() const { return m_start_info; } void start_info(start::cInfo i) { m_start_info = i; }

        //entity::Type next_level_start() const { return m_next_level_start; }  void next_level_start(entity::Type t) { m_next_level_start = t; }        

        U16 time_left_unlocked() const { return m_time_left_unlocked; }  void time_left_unlocked(cU16 t) { m_time_left_unlocked = t; }
        U16 time_to_unlock() const { return m_time_to_unlock; }
    };
}