module app.menu;
import app.config;
import core.console;
import core.input;

namespace sheet {
    MenuOptions::MenuOptions(cU16 window_w, cU16 window_h) {
        m_type = m_to = m_from = Type::menu_options;
        m_input = input::make();

        m_options_text.set_text("OPTIONS");
        m_options_text.position({ view().w / 2.0F - 32.0F, view().h / 2.0F - 64.0F });
    }
    MenuOptions::~MenuOptions() {
        input::erase(m_input);
    }

    void MenuOptions::update(cF32 ts) {
        if (is_pressed(input::Key::esc)) {
            release(input::Key::esc);
            transition(Type::menu_options, Type::menu_start);
        }        
    }
}