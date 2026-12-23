export module app.overlay;
import core.types;
import core.sheet;
import core.console;
import core.bitmap_text;
import core.input;
import core.line;
import core.transform;
import core.sprite;
import app.game.save;
import std;

export namespace sheet {
    class Overlay : public Object {
        static constexpr F32 CONSOLE_HALF_DOWN = -416.0F;
        static constexpr F32 CONSOLE_FULL_DOWN = -336.0F;

        BitmapText m_fps_text,
                   m_console_input_text;

        I32 m_console_bg_sprite = -1,
            m_console_transform = -1;

        F32 m_console_up_y   = -512.0F,
            m_console_down_y = CONSOLE_HALF_DOWN;

        F32 m_console_y     = 0.0F,
            m_console_vel_y = 0.0F;

        U16 m_console_max_lines = 35;

        std::deque<std::unique_ptr<BitmapText>> m_console_lines;
        
        std::string m_prev_log;        

        U8 m_time_left_to_update_console = 5;




    public:
        Overlay(cU16 window_w, cU16 window_h) {
            m_type = m_to = m_from = Type::overlay;
            m_input = input::make();

            m_console_transform = transform::make();
            transform::position_y(m_console_transform, m_console_up_y);

            m_console_bg_sprite = sprite::make("res/texture/console_bg.png");
            sprite::transform(m_console_bg_sprite, m_console_transform);
            sprite::rect(m_console_bg_sprite, { 0, 0, 512, 512 });
            sprite::layer(m_console_bg_sprite, NUM_VISIBLE_LAYERS - 1);


            m_fps_text.layer(NUM_VISIBLE_LAYERS - 1);
            m_fps_text.texture("res/texture/font/5_white.png");
            m_fps_text.font_size(5);



            m_console_input_text.transform(m_console_transform);
            m_console_input_text.layer(NUM_VISIBLE_LAYERS - 1);
            m_console_input_text.texture("res/texture/font/5_white.png");
            m_console_input_text.font_size(5);
            m_console_input_text.set_text("_");

            m_visible_layers.insert(m_fps_text.layer());
        }
        ~Overlay() {
            console::log("~Overlay()\n");
            input::erase(m_input);

            sprite::erase(m_console_bg_sprite);
            transform::erase(m_console_transform);

            m_fps_text.clear_text();
            //m_console_text.clear_text();
        }

        void update_console_lines();
        void handle_console_input();

        void update(cF32 ts);        
    };
}