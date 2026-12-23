export module app.game.entity.track;
import app.game.anim;
import app.game.entity;
import app.game.aabb;
import core.console;
import core.sprite;
import core.types;

export namespace entity {
    class Track : public Object {
        Vec2F m_parent_prev_direction = {};

        Vec2F m_reverse_direction = {};
    public:
        const char* class_name() override { return "entity::Track"; }
        Track() {
            m_input_limit = 1;
        }
        void update(cF32 dt) override {
            if (!m_parent) return;

            if (m_is_first_update) {
                m_is_first_update = false;
                //m_start_direction = direction();
                //direction(m_inputs.back()->direction());

                //if (m_type == Type::track_LR) {
                    
                //}
                sprite_load_shader("res/shader/test.vert", "res/shader/test2.frag");
                sprite_color({ 255,0,0 });

                m_parent_prev_direction = m_parent->direction();

                switch (m_type) {
                    case Type::track_corner_UL: {    
                        if (m_start_direction.x > 0.0F) {
                            m_reverse_direction = { 0.0F, 16.0F };
                        } else if (m_start_direction.y > 0.0F) {
                            m_reverse_direction = { 16.0F, 0.0F };
                        }
                        //console::log(to_string(type()), "::update() start direction: ", m_start_direction.x, " ", m_start_direction.y, "\n\n");
                        //console::log(class_name(), "::update() sprite layer: ", (int)sprite_layer(), "\n");
                        break;
                    }
                    case Type::track_corner_UR: {
                        if (m_start_direction.x < 0.0F) {
                            m_reverse_direction = { 0.0F, 16.0F };
                        } else if (m_start_direction.y > 0.0F) {
                            m_reverse_direction = { -16.0F, 0.0F };
                        }
                        break;
                    }
                    case Type::track_corner_DL: {
                        //console::log(to_string(type()), "::update() start direction: ", m_start_direction.x, " ", m_start_direction.y, "\n");

                        if (m_start_direction.x > 0.0F) {
                            m_reverse_direction = { 0.0F, -16.0F };
                        } else if (m_start_direction.y < 0.0F) {
                            m_reverse_direction = { 16.0F, 0.0F };
                        }
                        break;
                    }
                    case Type::track_corner_DR: {
                        if (m_start_direction.x < 0.0F) {
                            m_reverse_direction = { 0.0F, -16.0F };
                        } else if (m_start_direction.y < 0.0F) {
                            m_reverse_direction = { -16.0F, 0.0F };
                        }
                        break;
                    }
                    case Type::track_R_1x1_0: {
                        if (m_start_direction.x > 0.0F) {
                            m_reverse_direction = { 0.0F, 16.0F };
                        } else if (m_start_direction.y > 0.0F) {
                            m_reverse_direction = { 16.0F, 0.0F };
                        }
                        break;
                    }
                    case Type::track_R_1x1_1: {
                        if (m_start_direction.x < 0.0F) {
                            m_reverse_direction = { 0.0F, -16.0F };
                        } else if (m_start_direction.y < 0.0F) {
                            m_reverse_direction = { -16.0F, 0.0F };
                        }
                        break;
                    }
                    case Type::track_L_1x1_0: {
                        if (m_start_direction.x < 0.0F) {
                            m_reverse_direction = { 0.0F, 16.0F };
                        } else if (m_start_direction.y > 0.0F) {
                            m_reverse_direction = { -16.0F, 0.0F };
                        }
                        break;
                    }
                    case Type::track_L_1x1_1: {
                        if (m_start_direction.x > 0.0F) {
                            m_reverse_direction = { 0.0F, -16.0F };
                        } else if (m_start_direction.y < 0.0F) {
                            m_reverse_direction = { 16.0F, 0.0F };
                        }
                        break;
                    }
                    default: {
                        m_reverse_direction = -m_start_direction;
                        break;
                    }
                }
            }
            //m_time_left_alive = 0;

            if (m_parent and m_parent->direction() != m_parent_prev_direction) {
                //console::log(to_string(m_parent->type()), " state: ", to_string(m_parent->state()), "\n");
                m_parent_prev_direction = m_parent->direction();
                
                const bool is_reverse = m_parent->direction().x < 0.0F;

                //const bool is_reverse = direction() != m_start_direction;

                direction(is_reverse ? m_reverse_direction : m_start_direction);
            }

            //sprite()->is_hidden = false;

            //console::log("num inputs: ", m_inputs.size(), "\n");
            m_is_powered = false;
            m_time_left_alive = 0;
            for (auto& i : m_inputs) {
                /*if (i->type() == entity::Type::trigger) {
                    console::log("hello trigger\n");
                    if (!i->is_powered()) {
                        m_is_powered = false;
                        break;
                    }
                }*/
                if (i->is_powered()) {
                    m_is_powered = true;
                    if (i->time_left_alive() > 0) {
                        m_time_left_alive = U16_MAX;
                        break;
                    }
                }
            }
            if (!m_is_powered) {
                m_time_left_alive = 0;
            }
            sprite_is_hidden(!m_is_powered);

            //console::log("is_powered: ", m_is_powered, "\n");

            if (m_time_left_alive > 0) {
                //sprite()->rect = { 8, 8, 16, 16 };
                m_time_left_dead = U16_MAX;

                if (m_time_left_alive != U16_MAX) {
                    --m_time_left_alive;
                }
            } else {
                //sprite()->rect = { 4, 4, 16, 16 };
            }
        }
    };
}