export module app.edit.bar;
import core.bitmap_text;
import core.console;
import core.sprite;
import core.transform;
import core.types;
import std;


export constexpr U8 GRID_LAYER                  = 10,
                    GRID_MAP_LAYER              = 10,
                    SELECTION_ON_LEVEL_LAYER    = 10,
                    TILE_SET_BG_LAYER           = 10,
                    TILE_SET_LAYER              = 11,
                    SELECTION_ON_TILE_SET_LAYER = 11,
                    MENU_BG_LAYER               = 12,
                    MENU_TEXT_BG_LAYER          = 13,
                    MENU_TEXT_LAYER             = 14,
                    MOUSE_LAYER                 = 14;

class List {
private:
    bool m_is_hidden = true,
         m_is_mouse_over = false;

    I32 m_transform = -1,
        m_bg_sprite = -1;

    U16 m_bg_w = 8,
        m_bg_h = 8;

    Vec2F m_offset = { 0.0F, 8.0F };

    std::vector<std::unique_ptr<BitmapText>> m_text_items;

    std::string m_current_text;    
    I32 m_current_item = -1;
public:
    const std::string& current_text() const { return m_current_text; }
    I32                current_item() const { return m_current_item; }

    std::string text_at(std::size_t i) {
        return m_text_items.at(i)->string();
    }
    void reset_at(std::size_t i) {
        if (m_text_items.at(i)) {
            m_text_items.at(i).reset();
            //m_text_items.at(i).get()->clear_text();
        }
    }
    bool is_hidden() const { return m_is_hidden; }
    void is_hidden(bool q) {
        m_is_hidden = q;
    }
    bool is_mouse_over() const { return m_is_mouse_over; }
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

    Vec2F position() const { return transform::position(m_transform); } void position(cVec2F p) { transform::position(m_transform, p); }

    ~List() {
        //transform::erase(m_transform);
        sprite::erase(m_bg_sprite);
        m_text_items.clear();
    }
    void clear() {
        m_text_items.clear();
    }
    void make(cI32 transform, I32 bg_sprite, cU8 layer) {
        m_transform = transform;
        m_bg_sprite = bg_sprite;
        sprite::transform(bg_sprite, transform);
        sprite::layer(bg_sprite, layer);
        sprite::rect(bg_sprite, { 0, 0, m_bg_w, m_bg_h });
    }    
    bool push_back(const std::string& string) {
        std::unique_ptr<BitmapText> bitmap_text = std::make_unique<BitmapText>();
        bitmap_text->transform(m_transform);
        bitmap_text->layer(MENU_TEXT_LAYER);
        bitmap_text->offset({ 0.0F, m_text_items.size() * (F32)bitmap_text->font_size() });
        bitmap_text->set_text(string);

        cU16 w = string.size() * (int)bitmap_text->font_size();
        if (w > m_bg_w) {
            bg_w(w);
        }
        bg_h(((int)(bitmap_text->font_size() * (m_text_items.size() + 1))));
        m_text_items.emplace_back(std::move(bitmap_text));
        return true;
    }
    void load_directory(const std::filesystem::path& path) {
        m_text_items.clear();
        for (auto const& dir_entry : std::filesystem::directory_iterator{ path }) {

            std::string path_str = dir_entry.path().string();
            std::string separator_str;
            separator_str = (char)std::filesystem::path::preferred_separator;

            std::size_t res_path_pos = path_str.find("res" + separator_str, 0);
            console::log("menu::List::load() res_path_pos: ", res_path_pos, "\n");

            if (res_path_pos == std::string::npos) {
                console::log("sheet::Edit::add_to_menu_up_list() res" + separator_str + " not found!\n");
                return;
            }
            path_str.erase(0, res_path_pos);    // keep part after "res/level/"

            push_back(path_str);
        }
    }
    bool remove_file(const std::filesystem::path& path) {
        try {
            if (std::filesystem::remove(path)) {
                console::log("sheet::Edit::remove_level: ", path, " deleted\n");
            } else {
                console::error("sheet::Edit::remove_level: ", path, " not found\n");
            }
        } catch (const std::filesystem::filesystem_error& err) {
            console::error("sheet::Edit::remove_level filesystem error : ", err.what(), "\n");
            return false;
        }
        //load_menu_up_open_list(std::filesystem::current_path() / "res" / "level");
        return true;
    }

    void update(cVec2F mouse) {
        m_is_mouse_over = mouse.x >= m_offset.x + transform::position(m_transform).x + sprite::offset(m_bg_sprite).x + 0.0F   and
                          mouse.x <= m_offset.x + transform::position(m_transform).x + sprite::offset(m_bg_sprite).y + m_bg_w and
                          mouse.y >= m_offset.y + transform::position(m_transform).y + sprite::offset(m_bg_sprite).x + 0.0F   and
                          mouse.y <= m_offset.y + transform::position(m_transform).y + sprite::offset(m_bg_sprite).y + m_bg_h;

        //console::log("menu::List::update() is mouse over: ", m_is_mouse_over, "\n");

        m_current_text.clear();

        for (std::size_t i = 0; i < m_text_items.size(); ++i) {
            if (m_text_items.at(i)) {
                m_text_items.at(i)->is_hidden(m_is_hidden);
                m_text_items.at(i)->offset(m_offset + Vec2F{ 0.0F, (F32)(i * m_text_items.at(i)->font_size()) });

                if (!m_is_hidden) {
                    if (m_is_mouse_over) {
                        if (mouse.x >= m_text_items.at(i)->offset().x and mouse.x < m_bg_w and
                            mouse.y >= m_text_items.at(i)->offset().y and mouse.y < m_text_items.at(i)->offset().y + m_text_items.at(i)->font_size()
                            ) {
                            m_current_item = i;
                            //console::log("menu::List::update() text item: ", m_text_items.at(i)->string(), "\n");
                            m_current_text = m_text_items.at(i)->string();
                            m_text_items.at(i)->texture("res/texture/font/8_white.png");
                        } else {
                            m_text_items.at(i)->texture("res/texture/font/8_gray.png");
                        }
                    } else {
                        m_text_items.at(i)->texture("res/texture/font/8_gray.png");
                    }
                }
            }
        }
        //console::log("menu::List::update() is hidden: ", m_is_hidden, "\n");
        sprite::is_hidden(m_bg_sprite, m_is_hidden);
        sprite::offset(m_bg_sprite, m_offset);

        if (m_is_hidden or !m_is_mouse_over) {
            m_current_item = -1;
        }
    }
};

export namespace menu {
    class Bar {
        bool m_is_hidden     = true,
            m_prev_is_hidden = false,
            m_is_mouse_over  = false;

        U16 m_time_left_to_show = 0;
        U16 m_bg_w = 0;

        I32 m_transform = -1;
        Vec2F m_start_position = {};

        I32        m_bg_sprite;
        BitmapText m_label;
        List       m_list;
    public:
        const char* class_name() { return "menu::Bar"; }
        bool is_hidden() const { return m_is_hidden; }  void is_hidden(bool q) { m_is_hidden = q; }

        bool is_list_hidden() const { return m_list.is_hidden(); }
        bool is_mouse_over_list() const { return m_list.is_mouse_over(); }
        bool create(const std::string& text, cVec2F position) {
            m_transform = transform::make();
            m_start_position = position;
            transform::position(m_transform, position);

            //const std::string text = menu::to_string(label);

            m_label.transform(m_transform);
            m_label.layer(MENU_TEXT_LAYER);
            m_label.offset({ 0.0F, 0.0F });
            m_label.set_text(text);

            cU16 bg_w = (text.size() + 1) * (int)m_label.font_size();
            cU16 bg_h = (int)m_label.font_size();

            m_bg_w += bg_w;

            m_bg_sprite = sprite::make("res/texture/editor/menu_bg.png");
            sprite::rect(m_bg_sprite, { 0, 0, bg_w, bg_h });
            sprite::layer(m_bg_sprite, MENU_BG_LAYER);
            sprite::transform(m_bg_sprite, m_transform);
            sprite::offset(m_bg_sprite, { 0.0F, 0.0F });

            m_list.make(m_transform, sprite::make("res/texture/editor/menu_bg.png"), MENU_BG_LAYER);            
            return true;
        }
        void list_load_directory(const std::filesystem::path& path) {
            m_list.load_directory(path);
        }
        bool list_remove_file(const std::filesystem::path& path) {
            return m_list.remove_file(path);
        }
        const std::string& current_list_text() {
            return m_list.current_text();
        }

        void update(cVec2F mouse) {
            m_is_mouse_over = mouse.x >= transform::position(m_transform).x + m_label.offset().x                               and
                              mouse.x <= transform::position(m_transform).x + m_label.offset().x + sprite::rect(m_bg_sprite).w and
                              mouse.y >= transform::position(m_transform).y + m_label.offset().y                               and
                              mouse.y <= transform::position(m_transform).y + m_label.offset().y + sprite::rect(m_bg_sprite).h;

            if (m_is_mouse_over) {
                m_time_left_to_show = 4;
            }
            //console::log("menu::Bar::update() mouse: ", mouse.x, " ", mouse.y, "\n");

            if (m_is_hidden) {
                transform::position(m_transform, m_start_position + Vec2F{ 0.0F, -8.0F });                
            } else {
                transform::position(m_transform, m_start_position);
            }

            if (m_is_hidden) {
                m_list.is_hidden(true);
            } else {
                if (m_is_mouse_over) {
                    m_label.texture("res/texture/font/8_white.png");
                    m_list.is_hidden(false);
                } else {
                    m_label.texture("res/texture/font/8_gray.png");
                }
            }
            if (!m_is_mouse_over and !m_list.is_mouse_over()) {
                if (m_time_left_to_show > 0) {
                    --m_time_left_to_show;
                } else {
                    m_list.is_hidden(true);
                }
            }

            m_list.update(mouse);

            //console::log(class_name(), "::update() list current item: ", m_list.current_item(), "\n");
            //m_prev_is_hidden = m_is_hidden;
        }
    };
}