export module app.edit;
export import core.sheet;
import core.bitmap_text;
import core.console;
import core.input;
import core.sprite;
import core.transform;
import core.types;
import core.window;
import std;

namespace history {
    enum class Act { none = 0, place, replace, erase, move };
    const std::string_view to_string(const Act& act) {
        switch (act) {
            case history::Act::place:   return "place";
            case history::Act::replace: return "replace";
            case history::Act::erase:   return "erase";
            case history::Act::move:    return "move";
            default: return "";
        }
    }
    struct Info {
        I32   transform = -1;
        U8    layer        =  0,
              tile_set     =  0;
        RectI rect  = { 0, 0, 0, 0 };
        Vec2F offset       = { 0.0F, 0.0F };

        bool operator ==(const Info& other) {
            return (layer == other.layer and tile_set == other.tile_set and rect == other.rect and offset == other.offset);
        }
        bool operator !=(const Info& other) {
            return !operator ==(other);
        }
    };
};

namespace entity {
    struct Info {
        U8  set    = 0;
        U16 number = 0;

        bool operator <(const Info& other)  const {
            return set < other.set ? true : number < other.number;
        }
    };
}

namespace menu {
    enum class Label {
        open = 0, import
    };
    using cLabel = const Label;
    std::string to_string(cLabel l) {
        switch (l) {
            case Label::open:   return "open";
            case Label::import: return "import";            
        }
        return "";
    }
    class List {
    private:
        I32 m_transform = -1,
            m_bg_sprite = -1;

        U16 m_bg_w = 8,
            m_bg_h = 8;
    public:
        I32 transform() const { return m_transform; }
        I32 bg_sprite() const { return m_bg_sprite; }
        U16 bg_w() const { return m_bg_w; }        
        U16 bg_h() const { return m_bg_h; }
        void bg_w(cU16 w) {
            m_bg_w = w;
            sprite::rect_w(m_bg_sprite, w);
        }
        void bg_h(cU16 h) {
            m_bg_h = h;
            sprite::rect_h(m_bg_sprite, h);
        }

        Vec2F position() const  { return transform::position(m_transform); } void position(cVec2F p) { transform::position(m_transform, p); }

        std::vector<std::unique_ptr<BitmapText>> text_items;

        ~List() {
            transform::erase(m_transform);
            sprite::erase(m_bg_sprite);
            text_items.clear();
        }

        void make(cI32 transform, I32 bg_sprite, cU8 layer) {
            m_transform = transform;
            m_bg_sprite = bg_sprite;
            sprite::transform(bg_sprite, transform);
            sprite::layer(bg_sprite, layer);
            sprite::rect(bg_sprite, { 0, 0, m_bg_w, m_bg_h });
        }
        
    };
}

export namespace sheet {
    constexpr U8 GRID_LAYER                  = 10,
                 GRID_MAP_LAYER              = 10,
                 SELECTION_ON_LEVEL_LAYER    = 10,
                 TILE_SET_BG_LAYER           = 10,
                 TILE_SET_LAYER              = 11,
                 SELECTION_ON_TILE_SET_LAYER = 11,
                 MENU_BG_LAYER               = 12,
                 MENU_TEXT_BG_LAYER          = 13,
                 MENU_TEXT_LAYER             = 14,
                 MOUSE_LAYER                 = 14;

    class Edit : public Object {
    public:
        Edit(cU16 window_w, cU16 window_h, const std::filesystem::path& path);
        /*for (U8 i = 0; i < NUM_VISIBLE_LAYERS; ++i) {
            add_visible_layer(i);
        }*/

        /*Edit(cU16 window_w, cU16 window_h, const std::filesystem::path& path) {
            Edit(window_w, window_h);
            load_level_sprites(path);
        }*/
        ~Edit();

    private:
        I32 m_mouse_transform           = -1,
            m_level_transform           = -1,
            m_tile_set_transform        = -1,
            m_tile_set_bg_transform     = -1,
            m_grid_transform            = -1, m_grid_map_transform   = -1,
            m_menu_up_transform         = -1,
            m_menu_down_transform       = -1, m_menu_right_transform = -1;

        I32 m_menu_down_bg_sprite             = -1, m_menu_right_bg_sprite = -1,
            m_position_on_grid_map_sprite     = -1,
            m_save_sprite                     = -1,
            m_tile_set_sprite                 = -1, m_tile_set_bg_sprite   = -1,
            m_current_tile_sprite             = -1,
            m_grid_icon_sprite                = -1,
            m_active_layer_sprite             = -1,
            m_text_bar_bg_sprite              = -1,
            m_text_current_tile_set_bg_sprite = -1;

        std::vector<I32> m_is_hidden_layer_sprites,
                         m_mouse_sprites,
                         m_selection_on_tile_set_sprites,
                         m_selection_on_level_sprites,
                         m_moving_sprites;

        std::list<I32> m_level_sprites;

        std::vector<I32> m_grid_sprites,
                         m_grid_map_sprites;


        std::map<menu::Label, I32>                         m_menu_up_bar_bg_sprites;
        std::map<menu::Label, std::unique_ptr<BitmapText>> m_menu_up_bar_texts;
        std::map<menu::Label, menu::List>                  m_menu_up_lists;

        size_t m_typing_pos = 0;
        U16 m_time_typing_text_bar = 0;


        BitmapText m_text_current_tile_set,
                   m_text_bar,
                   m_info_message;

        Vec2F  m_mouse_tile_position;
        
        bool m_is_moving               = false,
             m_is_mouse_on_menu_up_bar = false, m_is_mouse_on_menu_up_list = false, m_is_mouse_on_menu_down = false,
             m_is_hidden_menu_up       =  true, m_is_hidden_menu_down      = false, m_is_hidden_menu_right  = false,
             m_is_hidden_grid          = false, m_is_hidden_grid_map       = true,
             m_is_showing_tile_set     = false,
             m_is_typing_text_bar      = false;

        std::pair<bool, size_t> m_is_asked_to_remove_level = { false, 0 };

        U8   m_level_brush_size    = 1,
             m_tile_set_brush_size = 1,
             m_tile_set            = 0, m_prev_tile_set = 255,
             m_layer               = 0;

        U16  m_tile_number = 0;
            
        U16  m_menu_up_w        = 0,
             m_timer            = 0,
             m_time_left_saving = 0, m_time_to_save = 10;

        std::vector<history::Info> m_undo_info_placed,
                                   m_undo_info_replaced,
                                   m_undo_info_erased,
                                   m_undo_info_moved;
        std::vector<history::Info> m_redo_info_placed,
                                   m_redo_info_replaced,
                                   m_redo_info_erased,
                                   m_redo_info_moved;
        
        std::vector<U16>        m_undo_counts,
                                m_redo_counts;
        U16                     m_last_undo_count = 0,
                                m_last_redo_count = 0;

        std::vector<history::Act>  m_undo_acts,
                                   m_redo_acts;

        std::filesystem::path m_grid_texture_path     = "res/texture/editor/grid_block.png",
                              m_grid_map_texture_path = "res/texture/tile_blue.png",
                              m_mouse_texture_path    = "res/texture/tile_selection.png",
                              m_level_path            = "",
                              m_prefab_path           = "",
                              m_level_directory       = "res/level/",
                              m_prefab_directory      = "res/prefab/";

        std::map<entity::Info, std::string> m_types;
        
        void handle_menu_up();
        bool add_to_menu_up_bar(menu::Label menu);

        void make_menu_up_list(menu::Label menu) {
            m_menu_up_lists[menu].make(transform::make(), sprite::make("res/texture/editor/menu_bg.png"), MENU_BG_LAYER);
        }
        void load_menu_up_list(menu::Label menu, const std::filesystem::path& level_dir_path);
        bool add_to_menu_up_list(menu::Label menu, const std::filesystem::path& level_path);
        bool remove_level(const std::filesystem::path& path);
        
        void handle_menu_down();
        void handle_menu_right();

        bool init_brush(U8 size);

        cI32 grid_sprite_at_offset(cVec2F offset);
        cI32 grid_map_sprite_at_offset(cVec2F offset);
        bool add_grid_at_offset(cVec2F offset);
        bool erase_grid_at_offset(cVec2F offset);
        bool clear_grid_sprites();

        //void clear_mouse_sprites();
                
        void init_tile_set(cU8 layer);
        void enter_tile_set();
        void exit_tile_set();
        void move_tile_set(cVec2F amount);
        bool select_on_tile_set(cVec2F offset);
        bool deselect_on_tile_set(cVec2F offset);
        bool move_selection_on_tile_set(cVec2F amount);
        bool deselect_all_on_tile_set();

        bool init_typing_text_bar();
        bool quit_typing_text_bar();
        void handle_typing_text_bar();
        bool shift_text_bar_typing_pos_left();
        bool shift_text_bar_typing_pos_right();
        bool save_typed_text_bar();

        bool save_types_to_bin();
        bool load_types_from_bin();
        bool load_types_from_text_file(const std::filesystem::path& path);

        void move_level(cVec2F amount);
        void move_level_to(cVec2F position);
        bool select_on_level(cVec2F offset);
        bool deselect_on_level(cVec2F offset);

        std::vector<I32> find_level_sprites_in_selection();

        void copy_selected_start_moving_on_level();
        void start_moving_selected_on_level();
        void clear_selected_on_level();
        void move_selected_on_level(cVec2F amount);
        void finish_moving_selected_on_level();
        void deselect_all_on_level();
        bool eyedropper_on_level(cVec2F offset);
        cI32 level_sprite_at_offset(cU8 layer, cVec2F offset);

        history::Act place_sprite_on_level(cU8 layer, cU8 tile_set, cRectI rect, cVec2F offset);
        history::Act erase_sprite_on_level(cU8 layer, cVec2F offset);
        
        void undo_last_act();
        void redo_last_act();
        void clear_level_sprites();
        void load_level_sprites(const std::filesystem::path& path);
        void import_prefab_sprites(const std::filesystem::path& path);

        void update(cF32 ts) override;
    };
}