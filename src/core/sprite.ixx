module;
#include <SFML/Graphics.hpp>

export module core.sprite;
import core.console;
import core.texture;
import core.transform;
import core.types;
import core.window;
import core.shader;
import std;

static U8 s_scale = 1;

struct Sprite {
private:    
    I32   m_id              = -1,
          m_transform       = -1;
    U8    m_layer           = 0,
          m_tile_set        = 0;
    F32   m_angle           = 0.0F,
          m_start_angle     = 0.0F;
    Vec2F m_origin          = { 0.0F, 0.0F },
          m_start_origin    = { 0.0F, 0.0F },
          m_offset          = { 0.0F, 0.0F },
          m_scale           = { 1.0F, 1.0F },
          m_start_offset    = { 0.0F, 0.0F },
          m_prev_position   = { 0.0F, 0.0F },
          m_level           = { 0.0F, 0.0F },
          m_center          = { 0.0F, 0.0F };
    Color m_color           = { 255, 255, 255 },
          m_start_color     = { 255, 255, 255 };
    RectI m_rect            = { 0, 0, 16, 16 };

    std::filesystem::path m_texture_path;
    sf::Sprite m_sf_sprite;
    sf::Texture* m_sf_texture;

    Shader m_shader;

    bool  m_is_bg           = false,
          m_is_debug        = false,
          m_is_hidden       = false,
          m_is_leftward     = false,
          m_is_upended      = false,
          m_is_in_view      = false,
          m_is_using_shader = false;
public:
    Sprite() = delete;
    Sprite(std::filesystem::path path) : m_texture_path(path),
                                         m_sf_sprite(*texture::load(path)),
                                         m_sf_texture(texture::load(path)) {
    }
    
    Sprite& operator=(const Sprite& other) {
        m_transform       = other.m_transform;
        m_layer           = other.m_layer;
        m_tile_set        = other.m_tile_set;
        m_angle           = other.m_angle;
        m_start_angle     = other.m_start_angle;
        m_origin          = other.m_origin;
        m_start_origin    = other.m_start_origin;
        m_offset          = other.m_offset;
        m_scale           = other.m_scale;
        m_start_offset    = other.m_start_offset;
        m_level           = other.m_level;
        m_center          = other.m_center;
        m_color           = other.m_color;
        m_start_color     = other.m_start_color;        
        m_rect            = other.m_rect;
        m_texture_path    = other.m_texture_path;
        m_sf_sprite       = other.m_sf_sprite;
        m_sf_texture      = other.m_sf_texture;
        m_is_debug        = other.m_is_debug;
        m_is_hidden       = other.m_is_hidden;
        m_is_leftward     = other.m_is_leftward;
        m_is_upended      = other.m_is_upended;
        m_is_in_view      = other.m_is_in_view;
        m_is_using_shader = other.m_is_using_shader;
        return *this;
    }
    I32   id()              const { return m_id;            } void id(cI32 id)             { m_id            = id; }
    I32   transform()       const { return m_transform;     } void transform(cI32 id)      { m_transform     = id; }
    U8    layer()           const { return m_layer;         } void layer(cU8 l)            { m_layer         =  l; }
    U8    tile_set()        const { return m_tile_set;      } void tile_set(cU8 t)         { m_tile_set      =  t; }
    bool  is_bg()           const { return m_is_bg;         } void is_bg(bool q)           { m_is_bg         =  q; }
    bool  is_debug()        const { return m_is_debug;      } void is_debug(bool q)        { m_is_debug      =  q; }
    bool  is_hidden()       const { return m_is_hidden;     } void is_hidden(bool q)       { m_is_hidden     =  q; }
    bool  is_leftward()     const { return m_is_leftward;   } void is_leftward(bool q)     { m_is_leftward   =  q; }
    bool  is_upended()      const { return m_is_upended;    } void is_upended(bool q)      { m_is_upended    =  q; }
    bool  is_in_view()      const { return m_is_in_view;    } void is_in_view(bool q)      { m_is_in_view    =  q; }
    bool  is_using_shader() const { return m_is_using_shader; }
    Vec2F prev_position()   const { return m_prev_position; } void prev_position(cVec2F p) { m_prev_position =  p; }
    Vec2F level()           const { return m_level;         } void level(cVec2F l)         { m_level         =  l; }
    Vec2F center()          const { return m_center;        } void center(cVec2F c)        { m_center        =  c; }
    Vec2F offset()          const { return m_offset;        } void offset(cVec2F o)        { m_offset        =  o; }
    void  offset_x(cF32 x)        { m_offset.x  = x; }    
    void  offset_y(cF32 y)        { m_offset.y  = y; }
    void  offset_add(cVec2F o)    { m_offset   += o; }
    void  offset_add_x(cF32 x)    { m_offset.x += x; }
    void  offset_add_y(cF32 y)    { m_offset.y += y; }
    Vec2F start_offset()    const { return m_start_offset;  } void start_offset(cVec2F s)  { m_start_offset  = s;  }
    Color color()           const { return m_color;         }
    void color(cColor c) {
        m_color = c;
        if (m_is_using_shader) {
            m_shader.color(m_color);
        }
    }
    void screen_color(cColor c) {
        if (m_is_using_shader) {
            m_shader.screen_color(c);
        }
    }
    Color start_color()     const { return m_start_color;   } void start_color(Color c)    { m_start_color   = c;  }
    Vec2U texture_extent() { return { m_sf_sprite.getTexture().getSize().x, m_sf_sprite.getTexture().getSize().y }; }
    sf::Sprite& sf_sprite() { return m_sf_sprite; }
    Shader& shader() { return m_shader; }
    void load_shader(const std::filesystem::path& vert_path, const std::filesystem::path& frag_path) {
        m_is_using_shader = m_shader.load(vert_path, frag_path);
    }
    const sf::Shader* sf_shader() { return m_shader.get_sf_shader(); }
    Vec2F origin() const { return m_origin; }
    void origin(cVec2F o) {
        m_origin = o;
        m_sf_sprite.setOrigin(sf::Vector2f(o.x, o.y));
    }
    Vec2F start_origin() const { return m_start_origin; } void start_origin(cVec2F o) { m_start_origin = o; }
    F32 start_angle()    const { return m_start_angle;  } void start_angle(cF32 a)    { m_start_angle  = a; }
    F32 angle()          const { return m_angle;        }
    void angle(F32 degrees) {
        if (degrees > 360.0F) degrees -= 360.0F;
        m_angle = degrees + m_start_angle;
        if (m_angle > 360.0F) m_angle -= 360.0F;

        m_sf_sprite.setRotation(sf::degrees(m_angle));
    }    
    void angle_add(cF32 degrees) {
        m_angle += degrees;
        if      (m_angle > 360.0F)  m_angle -= 360.0F;
        else if (m_angle < -360.0F) m_angle += 360.0F;
        m_sf_sprite.setRotation(m_sf_sprite.getRotation() + sf::degrees(degrees));
    }
    cF32 radians() const {
        return sf::degrees(m_angle).asRadians();
    }
    std::filesystem::path texture_path() const { return m_texture_path; }
    bool texture(const std::filesystem::path path) {
        if (m_texture_path == path) return false;
        //console::log("Sprite texture: ", path, "\n");
        m_texture_path = path;
        m_sf_texture = texture::load(path);
        if (!m_sf_texture) return false;
        m_sf_sprite.setTexture(*m_sf_texture, true);
        m_sf_sprite.setTextureRect(sf::IntRect({ (I32)m_rect.x, (I32)m_rect.y }, { (I32)m_rect.w, (I32)m_rect.h }));
        return true;
    }
    RectI rect() const { return m_rect; }
    void rect(cRectI rect) {
        m_rect = rect;
        m_sf_sprite.setTextureRect(sf::IntRect({ rect.x, rect.y }, { rect.w, rect.h }));
    }
    void rect_x(cI32 x) {
        m_rect.x = x;
        m_sf_sprite.setTextureRect(sf::IntRect({ m_rect.x, m_rect.y }, { m_rect.w, m_rect.h }));
    }
    void rect_y(cI32 y) {
        m_rect.y = y;
        m_sf_sprite.setTextureRect(sf::IntRect({ m_rect.x, m_rect.y }, { m_rect.w, m_rect.h }));
    }
    void rect_w(cI32 w) {
        m_rect.w = w;
        m_sf_sprite.setTextureRect(sf::IntRect({ m_rect.x, m_rect.y }, { m_rect.w, m_rect.h }));
    }
    void rect_h(cI32 h) {
        m_rect.h = h;
        m_sf_sprite.setTextureRect(sf::IntRect({ m_rect.x, m_rect.y }, { m_rect.w, m_rect.h }));
    }
    Vec2F scale() const  { return m_scale; }
    void scale(cVec2F s) { m_scale   = s;  }
    void scale_x(cF32 x) { m_scale.x = x;  }
    void scale_y(cF32 y) { m_scale.y = y;  }
    void update() {
        rect(m_rect);
        m_sf_sprite.setOrigin({ m_origin.x, m_origin.y });

        m_sf_sprite.setScale({ (m_is_leftward ? -m_scale.x : m_scale.x) * s_scale, (m_is_upended ? -m_scale.y : m_scale.y) * s_scale});

        //if (position != prev_position) {
            //m_transformed_position = position + position();
            //prev_position = position;
            //center = { position.x + rect.w / 2.0F, position.y + rect.h / 2.0F };
            //console::log("sprite::Sprite::update position: ", prev_position.x, " ", position().x, "  ", prev_position.y, " ", position().y, "\n");        
        m_sf_sprite.setPosition({ (transform::position(m_transform).x + m_offset.x + m_origin.x) * s_scale,
                                  (transform::position(m_transform).y + m_offset.y + m_origin.y) * s_scale });
        //}
    }
};

std::vector<Sprite*> s_sprites;
std::vector<I32>     s_unused_ids;

export namespace sprite {
    constexpr bool is_valid(cI32 i) { return (!s_sprites.empty() and i >= 0 and i < s_sprites.size() and s_sprites.at(i)) ? true : false; }

    struct Data {
        U8 tile_set, layer;
        U16 source_y, source_x, y, x;
        Data() : tile_set(0), layer(0), source_y(0), source_x(0), y(0), x(0) {}
    };

    std::vector<I32> ids_in_layer(cU8 layer) {
        std::vector<I32> same_layer_object_ids;
        std::for_each(s_sprites.cbegin(), s_sprites.cend(), [&](Sprite* i) {
                if (i and i->id() != -1 and !i->is_bg() and i->layer() == layer and !i->is_hidden()) {
                    same_layer_object_ids.emplace_back(i->id());
                }
            }
        );
        return same_layer_object_ids;
    }

    std::vector<I32> bg_ids_in_layer(cU8 layer) {
        std::vector<I32> same_layer_bg_ids;
        std::for_each(s_sprites.cbegin(), s_sprites.cend(), [&](Sprite* i) {
            if (i and i->id() != -1 and i->is_bg() and i->layer() == layer and !i->is_hidden()) {
                same_layer_bg_ids.emplace_back(i->id());
            }
            }
        );
        return same_layer_bg_ids;
    }

    std::size_t  size()        { return s_sprites.size();    }
    std::size_t  unused_size() { return s_unused_ids.size(); }
    Sprite* get(cI32 i)   { return is_valid(i) ? s_sprites.at(i) : nullptr; }

    void  update(cI32 i)         { if (is_valid(i)) s_sprites.at(i)->update(); }
        
    I32   transform(cI32 i)      { return is_valid(i) ? s_sprites.at(i)->transform()     :     -1;  }
    U8    layer(cI32 i)          { return is_valid(i) ? s_sprites.at(i)->layer()         :      0;  }
    U8    tile_set(cI32 i)       { return is_valid(i) ? s_sprites.at(i)->tile_set()      :      0;  } 
    bool  is_bg(cI32 i)          { return is_valid(i) ? s_sprites.at(i)->is_bg()         :  false;  }
    bool  is_debug(cI32 i)       { return is_valid(i) ? s_sprites.at(i)->is_debug()      :  false;  }
    bool  is_hidden(cI32 i)      { return is_valid(i) ? s_sprites.at(i)->is_hidden()     :  false;  }
    bool  is_leftward(cI32 i)    { return is_valid(i) ? s_sprites.at(i)->is_leftward()   :  false;  }
    bool  is_upended(cI32 i)     { return is_valid(i) ? s_sprites.at(i)->is_upended()    :  false;  }
    bool  is_in_view(cI32 i)     { return is_valid(i) ? s_sprites.at(i)->is_in_view()    :  false;  }
    Vec2F offset(cI32 i)         { return is_valid(i) ? s_sprites.at(i)->offset()        : Vec2F{}; }
    Vec2F start_offset(cI32 i)   { return is_valid(i) ? s_sprites.at(i)->start_offset()  : Vec2F{}; }
    Vec2F prev_position(cI32 i)  { return is_valid(i) ? s_sprites.at(i)->prev_position() : Vec2F{}; }
    Vec2F level(cI32 i)          { return is_valid(i) ? s_sprites.at(i)->level()         : Vec2F{}; }
    Vec2F origin(cI32 i)         { return is_valid(i) ? s_sprites.at(i)->origin()        : Vec2F{}; }
    Vec2F start_origin(cI32 i)   { return is_valid(i) ? s_sprites.at(i)->start_origin()  : Vec2F{}; }
    Vec2F center(cI32 i)         { return is_valid(i) ? s_sprites.at(i)->center()        : Vec2F{}; }
    F32   angle(cI32 i)          { return is_valid(i) ? s_sprites.at(i)->angle()         :    0.0F; }
    F32   start_angle(cI32 i)    { return is_valid(i) ? s_sprites.at(i)->start_angle()   :    0.0F; }
    F32   radians(cI32 i)        { return is_valid(i) ? s_sprites.at(i)->radians()       :    0.0F; }
    Color color(cI32 i)          { return is_valid(i) ? s_sprites.at(i)->color()         : Color{}; }
    Color start_color(cI32 i)    { return is_valid(i) ? s_sprites.at(i)->start_color()   : Color{}; }
    RectI rect(cI32 i)           { return is_valid(i) ? s_sprites.at(i)->rect()          : RectI{}; }
    Vec2F scale(cI32 i)          { return is_valid(i) ? s_sprites.at(i)->scale()         : Vec2F{}; }
    Vec2U texture_extent(cI32 i)   { return is_valid(i) ? s_sprites.at(i)->texture_extent()  : Vec2U{}; }
    std::filesystem::path texture_path(cI32 i) { return is_valid(i) ? s_sprites.at(i)->texture_path() : ""; }

    void transform(cI32 i, cI32 t)       { if (is_valid(i)) s_sprites.at(i)->transform(t);     }
    void layer(cI32 i, cU8 l)            { if (is_valid(i)) s_sprites.at(i)->layer(l);         }
    void tile_set(cI32 i, cU8 t)         { if (is_valid(i)) s_sprites.at(i)->tile_set(t);      }
    void is_bg(cI32 i, bool q)           { if (is_valid(i)) s_sprites.at(i)->is_bg(q);         }
    void is_debug(cI32 i, bool q)        { if (is_valid(i)) s_sprites.at(i)->is_debug(q);      }
    void is_hidden(cI32 i, bool q)       { if (is_valid(i)) s_sprites.at(i)->is_hidden(q);     }
    void is_leftward(cI32 i, bool q)     { if (is_valid(i)) s_sprites.at(i)->is_leftward(q);   }
    void is_upended(cI32 i, bool q)      { if (is_valid(i)) s_sprites.at(i)->is_upended(q);    }
    void offset(cI32 i, cVec2F o)        { if (is_valid(i)) s_sprites.at(i)->offset(o);        }
    void offset_x(cI32 i, cF32 x)        { if (is_valid(i)) s_sprites.at(i)->offset_x(x);      }
    void offset_y(cI32 i, cF32 y)        { if (is_valid(i)) s_sprites.at(i)->offset_y(y);      }
    void offset_add(cI32 i, cVec2F o)    { if (is_valid(i)) s_sprites.at(i)->offset_add(o);    }
    void start_offset(cI32 i, cVec2F s)  { if (is_valid(i)) s_sprites.at(i)->start_offset(s);  }
    void origin(cI32 i, cVec2F o)        { if (is_valid(i)) s_sprites.at(i)->origin(o);        }
    void start_origin(cI32 i, cVec2F o)  { if (is_valid(i)) s_sprites.at(i)->start_origin(o);  }
    void prev_position(cI32 i, cVec2F p) { if (is_valid(i)) s_sprites.at(i)->prev_position(p); }
    void level(cI32 i, cVec2F l)         { if (is_valid(i)) s_sprites.at(i)->level(l);         }    
    void angle_add(cI32 i, cF32 a)       { if (is_valid(i)) s_sprites.at(i)->angle_add(a);     }
    void angle(cI32 i, cF32 a)           { if (is_valid(i)) s_sprites.at(i)->angle(a);         }
    void start_angle(cI32 i, cF32 a)     { if (is_valid(i)) s_sprites.at(i)->start_angle(a);   }
    void color(cI32 i, cColor c)         { if (is_valid(i)) s_sprites.at(i)->color(c);         }
    void screen_color(cI32 i, cColor c)  { if (is_valid(i)) s_sprites.at(i)->screen_color(c);  }
    void start_color(cI32 i, cColor c)   { if (is_valid(i)) s_sprites.at(i)->start_color(c);   }
    void rect(cI32 i, RectI r)           { if (is_valid(i)) s_sprites.at(i)->rect(r);          }
    void rect_x(cI32 i, cI32 x)          { if (is_valid(i)) s_sprites.at(i)->rect_x(x);        }
    void rect_y(cI32 i, cI32 y)          { if (is_valid(i)) s_sprites.at(i)->rect_y(y);        }
    void rect_w(cI32 i, cI32 w)          { if (is_valid(i)) s_sprites.at(i)->rect_w(w);        }
    void rect_h(cI32 i, cI32 h)          { if (is_valid(i)) s_sprites.at(i)->rect_h(h);        }
    void scale(cI32 i, cVec2F s)         { if (is_valid(i)) s_sprites.at(i)->scale(s);         }
    void scale_x(cI32 i, cI32 x)         { if (is_valid(i)) s_sprites.at(i)->scale_x(x);       }
    void scale_y(cI32 i, cI32 y)         { if (is_valid(i)) s_sprites.at(i)->scale_y(y);       }
    void texture(cI32 i, const std::filesystem::path path) { if (is_valid(i)) s_sprites.at(i)->texture(path); }

    void load_shader(cI32 i, const std::filesystem::path& vert_path, const std::filesystem::path& frag_path) {
        if (is_valid(i)) s_sprites.at(i)->load_shader(vert_path, frag_path);
    }
    
    cI32 make(const std::filesystem::path& path) {
        Sprite* object = new Sprite(path);
        if (!s_unused_ids.empty()) {
            object->id(s_unused_ids.back());
            s_unused_ids.pop_back();
            //console::log("sprite::make unused: ", object->id, "\n");
            if (!s_sprites.empty() and object->id() >= 0 and object->id() < s_sprites.size() and s_sprites.at(object->id())) {
                delete s_sprites.at(object->id());
                //s_sprites.at(object->id) = nullptr;
            }
            s_sprites.at(object->id()) = object;
        }
        else {
            object->id(s_sprites.size());
            //console::log("sprite::make id: ", object->id, "\n");
            s_sprites.emplace_back(object);
        }
        return object->id();
    }
    bool erase(cI32 i) {
        if (!is_valid(i)) {
            //console::log("sprite::erase ", i, " can't do it! size: ", s_sprites.size(), "\n");
            return false;
        }
        //console::log("sprite::erase() ", i, "\n");
        delete s_sprites.at(i);
        s_sprites.at(i) = nullptr;
        s_unused_ids.emplace_back(i);
        return true;        
    }
    void clear() {
        for (I32 i = 0; i < s_sprites.size(); ++i) {
            erase(i);
        }
        s_sprites.clear();
        s_unused_ids.clear();
    }
    void update() {
        for (auto& i : s_sprites) {
            if (i) i->update();
        }
    }    
    void draw(std::unique_ptr<Window>& window, cI32 i) {
        if (!window or !(is_valid(i)) or s_sprites.at(i)->is_hidden()) return;
        if (transform::position(s_sprites.at(i)->transform()).x + s_sprites.at(i)->offset().x < (I32)window->view().x - s_sprites.at(i)->rect().w or
            transform::position(s_sprites.at(i)->transform()).x + s_sprites.at(i)->offset().x > window->view().w or
            transform::position(s_sprites.at(i)->transform()).y + s_sprites.at(i)->offset().y < (I32)window->view().y - s_sprites.at(i)->rect().h or
            transform::position(s_sprites.at(i)->transform()).y + s_sprites.at(i)->offset().y > window->view().h) {
            s_sprites.at(i)->is_in_view(false);
            return;
        }
        s_sprites.at(i)->is_in_view(true);

        s_scale = window->scale();

        if (s_sprites.at(i)->is_using_shader()) {
            s_sprites.at(i)->screen_color(window->screen_color());
            window->draw_sf_sprite(s_sprites.at(i)->sf_sprite(), s_sprites.at(i)->sf_shader());
        }
        else {
            window->draw_sf_sprite(s_sprites.at(i)->sf_sprite());
        }

    }
    void draw_in_layer(std::unique_ptr<Window>& window, cU8 layer) {
        for (const auto& i : ids_in_layer(layer)) {
            if (is_valid(i) and !is_hidden(i)) {
                draw(window, i);
            }
        }
    }
    void draw_bg_in_layer(std::unique_ptr<Window>& window, cU8 layer) {
        for (const auto& i : bg_ids_in_layer(layer)) {
            if (is_valid(i) and !is_hidden(i)) {
                draw(window, i);
            }
        }        
    }
    void save_prefab(const std::filesystem::path& path, std::vector<I32>& sprites) {
        std::ofstream out_file(path, std::ios::out | std::ios::binary);

        cU16 size = (U16)sprites.size();

        out_file.write((char*)&size, sizeof(U16));

        for (auto& i : sprites) {
            U8  tile_set = s_sprites.at(i)->tile_set();
            U8  layer    = s_sprites.at(i)->layer();
            U16 source_y = (U16)s_sprites.at(i)->rect().y,
                 source_x = (U16)s_sprites.at(i)->rect().x;
            U16 y        = (U16)s_sprites.at(i)->offset().y,
                 x        = (U16)s_sprites.at(i)->offset().x;

            out_file.write(reinterpret_cast<char*>(&tile_set), sizeof(tile_set));
            out_file.write(reinterpret_cast<char*>(&layer),    sizeof(layer));
            out_file.write(reinterpret_cast<char*>(&source_y), sizeof(source_y));
            out_file.write(reinterpret_cast<char*>(&source_x), sizeof(source_x));
            out_file.write(reinterpret_cast<char*>(&y),        sizeof(y));
            out_file.write(reinterpret_cast<char*>(&x),        sizeof(x));
            console::log("sprite::save_prefab() source: ", source_x, " ", source_y, "\n");
        }
        out_file.close();
    }
    void save_level(const std::filesystem::path& path, std::vector<I32>& grid_sprites) {
        console::log("sprite::save_level...");

        std::sort(grid_sprites.begin(), grid_sprites.end(),
                  [](cI32 a, cI32 b) { return s_sprites.at(a)->offset() < s_sprites.at(b)->offset(); }
        );

        std::vector<Sprite*> to_save;
        for (auto& i : grid_sprites) {
            cU16   rows    = s_sprites.at(i)->rect().h / 16;
            cU16   columns = s_sprites.at(i)->rect().w / 16;
            cVec2F offset  = s_sprites.at(i)->offset();

            for (U8 layer = 0; layer < NUM_LEVEL_LAYERS; ++layer) {
                for (U16 y = 0; y < rows; ++y) {
                    for (U16 x = 0; x < columns; ++x) {                                                        
                        /*std::for_each(m_objects.cbegin(), m_objects.cend(),
                        [&](Sprite* i) { if (i and i->offset == offset + Vec2F{ x * 16.0F, y * 16.0F }) sprites_to_save.emplace_back(i); }
                        );*/
                        for (auto& sprite : s_sprites) {
                            if (!sprite) continue;
                            if (sprite->layer() == layer and sprite->offset() == offset + Vec2F{x * 16.0F, y * 16.0F}) {
                                to_save.emplace_back(sprite);
                            }
                        }
                    }
                }
            }
        }
        console::log("size: ", to_save.size(), "...");

        U16 size = (U16)to_save.size();

        std::ofstream out_file(path, std::ios::out | std::ios::binary);
        out_file.write(reinterpret_cast<char*>(&size), sizeof(U16));

        for (auto& i : to_save) {
            if (!i) continue;
            //console::log((int)i->layer, " ", i->offset.y, " ", i->offset.x, " ");

            U8  tile_set = i->tile_set();
            U8  layer    = i->layer();
            U16 source_y = (U16)i->rect().y,
                source_x = (U16)i->rect().x;
            U16 y        = (U16)i->offset().y,
                x        = (U16)i->offset().x;

            out_file.write(reinterpret_cast<char*>(&tile_set), sizeof(tile_set));
            out_file.write(reinterpret_cast<char*>(&layer),    sizeof(layer));
            out_file.write(reinterpret_cast<char*>(&source_y), sizeof(source_y));
            out_file.write(reinterpret_cast<char*>(&source_x), sizeof(source_x));
            out_file.write(reinterpret_cast<char*>(&y),        sizeof(y));
            out_file.write(reinterpret_cast<char*>(&x),        sizeof(x));
        }
        out_file.close();
        console::log("done\n");
    }
    std::vector<Data> load_level_data(const std::filesystem::path& path) {
        std::ifstream in_file(path, std::ios::in | std::ios::binary);
        if (!in_file.is_open()) return {};

        U16 size = 0;
        in_file.read(reinterpret_cast<char*>(&size), sizeof(U16));
        std::vector<Data> sprite_data_vec;
        for (U16 i = 0; i < size; ++i) {
            Data sprite_data{};
            in_file.read(reinterpret_cast<char*>(&sprite_data.tile_set), sizeof(U8));
            in_file.read(reinterpret_cast<char*>(&sprite_data.layer),    sizeof(U8));
            in_file.read(reinterpret_cast<char*>(&sprite_data.source_y), sizeof(U16));
            in_file.read(reinterpret_cast<char*>(&sprite_data.source_x), sizeof(U16));
            in_file.read(reinterpret_cast<char*>(&sprite_data.y),        sizeof(U16));
            in_file.read(reinterpret_cast<char*>(&sprite_data.x),        sizeof(U16));
            sprite_data_vec.emplace_back(sprite_data);
        }
        in_file.close();
        return sprite_data_vec;
    }
}