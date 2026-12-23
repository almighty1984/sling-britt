export module core.trait.sprite;
import core.sprite;
import core.types;
import std;

export namespace sprite {
    class Trait {
    protected:
        I32 m_sprite = -1;        
    public:
        void  sprite_update()                       const { sprite::update(m_sprite);              }
                                                    
        I32   sprite()                              const { return m_sprite;                       }
        Color sprite_color()                        const { return sprite::color(m_sprite);        }
        RectI sprite_rect()                         const { return sprite::rect(m_sprite);         }
        F32   sprite_angle()                        const { return sprite::angle(m_sprite);        }
        F32   sprite_radians()                      const { return sprite::radians(m_sprite);      }
        Vec2F sprite_offset()                       const { return sprite::offset(m_sprite);       }
        Vec2F sprite_start_offset()                 const { return sprite::start_offset(m_sprite); }
        Vec2F sprite_origin()                       const { return sprite::origin(m_sprite);       }
        Vec2F sprite_start_origin()                 const { return sprite::start_origin(m_sprite); }
        Vec2F sprite_scale()                        const { return sprite::scale(m_sprite);        }
        bool  sprite_is_leftward()                  const { return sprite::is_leftward(m_sprite);  }
        bool  sprite_is_upended()                   const { return sprite::is_upended(m_sprite);   }
        bool  sprite_is_hidden()                    const { return sprite::is_hidden(m_sprite);    }
        U8    sprite_layer()                        const { return sprite::layer(m_sprite);        }
        std::filesystem::path sprite_texture_path() const { return sprite::texture_path(m_sprite); }

        void sprite(cI32 id)                              { m_sprite = id; }
        void sprite_color(cColor c)                 const { sprite::color(m_sprite, c);        }
        void sprite_rect(cRectI r)                  const { sprite::rect(m_sprite, r);         }
        void sprite_rect_x(cF32 x)                  const { sprite::rect_x(m_sprite, x);       }
        void sprite_rect_y(cF32 y)                  const { sprite::rect_y(m_sprite, y);       }
        void sprite_rect_w(cF32 w)                  const { sprite::rect_w(m_sprite, w);       }
        void sprite_rect_h(cF32 h)                  const { sprite::rect_h(m_sprite, h);       }
        void sprite_angle(cF32 a)                   const { sprite::angle(m_sprite, a);        }
        void sprite_angle_add(cF32 a)               const { sprite::angle_add(m_sprite, a);    }
        void sprite_offset(cVec2F o)                const { sprite::offset(m_sprite, o);       }
        void sprite_offset_x(cF32 x)                const { sprite::offset_x(m_sprite, x);     }
        void sprite_offset_y(cF32 y)                const { sprite::offset_y(m_sprite, y);     }
        void sprite_start_offset(cVec2F o)          const { sprite::start_offset(m_sprite, o); }
        void sprite_origin(cVec2F o)                const { sprite::origin(m_sprite, o);       }
        void sprite_is_leftward(bool q)             const { sprite::is_leftward(m_sprite, q);  }
        void sprite_is_upended(bool q)              const { sprite::is_upended(m_sprite, q);   }
        void sprite_is_hidden(bool q)               const { sprite::is_hidden(m_sprite, q);    }
        void sprite_layer(cU8 l)                    const { sprite::layer(m_sprite, l);        }
        void sprite_scale(cVec2F s)                 const { sprite::scale(m_sprite, s);        }
        void sprite_scale_x(cF32 x)                 const { sprite::scale_x(m_sprite, x);      }
        void sprite_scale_y(cF32 y)                 const { sprite::scale_y(m_sprite, y);      }
        void sprite_texture(const std::filesystem::path& p) { sprite::texture(m_sprite, p); }
        void sprite_load_shader(const std::filesystem::path& path_vert, const std::filesystem::path& path_frag) {
            sprite::load_shader(m_sprite, path_vert, path_frag);
        }
    };
}