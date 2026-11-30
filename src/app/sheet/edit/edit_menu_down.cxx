module app.edit;
import core.console;
import core.input;
import core.transform;
import core.sprite;
import core.types;

namespace sheet {
    bool Edit::init_brush(U8 size) {
        if (size > 5) size = 1;

        if (m_mouse_sprites.size() == size) return false;
        
        Vec2F start{}, end{};
        switch (size) {
            case 1: start = {  0.0F,  0.0F }, end = { 16.0F, 16.0F }; break;
            case 2: start = {  0.0F,  0.0F }, end = { 32.0F, 32.0F }; break;
            case 3: start = {-16.0F,-16.0F }, end = { 32.0F, 32.0F }; break;
            case 4: start = {-16.0F,-16.0F }, end = { 48.0F, 48.0F }; break;
            case 5: start = {-32.0F,-32.0F }, end = { 48.0F, 48.0F }; break;
        }

        for (const auto& i : m_mouse_sprites) {
            sprite::erase(i);
        }
        m_mouse_sprites.clear();

        console::log("sheet::Edit::init_brush sprite: ");
        for (F32 x = start.x; x < end.x; x += 16.0F) {
            for (F32 y = start.y; y < end.y; y += 16.0F) {
                cI32 sprite = sprite::make(m_mouse_texture_path);
                //sprite::id(sprite, sprite);
                sprite::transform(sprite, m_mouse_transform);
                sprite::layer(sprite, 13);
                sprite::offset(sprite, { x,y });
                
                m_mouse_sprites.push_back(sprite);
                console::log(sprite, " ");
            }
        }
        console::log("\n");
        return true;
    }
    void Edit::handle_menu_down() {
        cVec2F position = m_mouse_tile_position;

        input::Button button = input::Button::none;
        if      (is_pressed(input::Button::left))   button = input::Button::left;        
        else if (is_pressed(input::Button::right))  button = input::Button::right;        
        else if (is_pressed(input::Button::middle)) button = input::Button::middle;        
        if (button == input::Button::none) return;        

        if (m_is_showing_tile_set) {
            if (m_tile_set == 255 and
                position.x == transform::position(m_menu_down_transform).x + sprite::offset(m_save_sprite).x and
                position.y == transform::position(m_menu_down_transform).y + sprite::offset(m_save_sprite).y) {
                switch (button) {
                    case input::Button::left: {
                        m_time_left_saving = m_time_to_save;
                        save_types_to_bin();
                        break;
                    }
                    case input::Button::right: {
                        release(button);
                        if (!m_is_typing_text_bar) {
                            init_typing_text_bar();
                            m_is_typing_text_bar = true;
                        } else {
                            quit_typing_text_bar();
                            save_typed_text_bar();
                            m_is_typing_text_bar = false;
                        }
                        break;
                    }
                    case input::Button::middle: {
                        load_types_from_bin();
                        break;
                    }
                }                
                return;
            }            
        }
        else if (!m_is_showing_tile_set) {
            if (position.x == transform::position(m_menu_down_transform).x + sprite::offset(m_grid_icon_sprite).x and
                position.y == transform::position(m_menu_down_transform).y + sprite::offset(m_grid_icon_sprite).y) {

                release(button);                
                console::log("sheet::Edit::init_brush() position: ", m_mouse_tile_position.x, " ", m_mouse_tile_position.y, "  ", view().w, " ", view().h, "\n");

                switch (button) {
                    case input::Button::right: {
                        m_is_hidden_grid_map = !m_is_hidden_grid_map;
                        for (auto& i : m_grid_map_sprites) {
                            sprite::is_hidden(i, m_is_hidden_grid_map);
                        }
                        sprite::is_hidden(m_position_on_grid_map_sprite, m_is_hidden_grid_map);
                        break;
                    }
                    case input::Button::left: {
                        m_is_hidden_grid = !m_is_hidden_grid;
                        for (auto& i : m_grid_sprites) {
                            sprite::is_hidden(i, m_is_hidden_grid);
                        }
                        break;
                    }
                }
                return;
            }

            if (position.x == transform::position(m_menu_down_transform).x + sprite::offset(m_save_sprite).x and
                position.y == transform::position(m_menu_down_transform).y + sprite::offset(m_save_sprite).y) {
                
                release(button);

                switch (button) {
                    case input::Button::left: {
                        console::log("sheet::Edit::handle_menu_down() save\n");
                        m_time_left_saving = m_time_to_save;
                        save_typed_text_bar();
                        break;
                    }
                    case input::Button::right: {
                        if (!m_is_typing_text_bar) {
                            init_typing_text_bar();
                            m_is_typing_text_bar = true;
                        } else {
                            quit_typing_text_bar();
                        }
                        break;
                    }
                }
            }
        }
    }    
}