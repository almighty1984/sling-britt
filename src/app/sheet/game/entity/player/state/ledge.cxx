module app.game.entity.player;
import app.config;
import app.game.aabb;
import app.game.camera;
import core.console;
import app.game.health;
import app.game.particle_spawn;
import std;

namespace entity {
    void Player::state_ledge(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_water_line_y = 0.0F;
            sound_stop("wall_slide");
            sound_stop("hover");

            sprite_texture("res/texture/entity/player/britt.png");
            sprite_is_hidden(false);
            if (sprite_angle() != 0.0F) {
                //sprite_is_leftward(velocity().x < 0.0F);
                sprite_is_upended(false);
                sprite_angle(0.0F);
            }
            sprite::is_hidden(m_sling_shot_sprite, true);
            sprite::is_hidden(m_sling_shot_bg_sprite, true);
            sprite::is_hidden(m_target_sprite, true);
            for (auto& i : m_aabbs) {                
                aabb::is_active(i, aabb::name(i) == aabb::Name::body);
            }
            reset_anim("ledge");

            sound_position("ledge", { position().x - app::config::extent().x / 2.0F,
                                      position().y - app::config::extent().y / 2.0F });
            sound_play("ledge");

            //console::log(class_name(), "::state_ledge() is near walls: ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");
            

            if (m_near_object_L) {
                console::log(class_name(), "::state_ledge() is near object L: ", to_string(m_near_object_L->type()), "\n");
            } else if (m_near_object_R) {
                console::log(class_name(), "::state_ledge() is near object R: ", to_string(m_near_object_R->type()), "\n");
            }
        }
        if (m_near_object_L) {
            m_is_near_wall_L = true;
        } else if (m_near_object_R) {
            m_is_near_wall_R = true;
        }
        sprite_is_leftward(m_is_near_wall_L);
        //console::log(class_name(), "::state_ledge() is leftward: ", sprite_is_leftward(), " near wall L: ", m_is_near_wall_L, "\n");

        m_is_on_ground = false;
        m_num_jumps = 0;
        /*if (m_time_left_jump_again > 0) {
            --m_time_left_jump_again;
        } else {
            m_num_jumps = 0;
        }*/

        set_anim("ledge");

        //sprite_is_leftward(m_is_near_wall_L);

        deceleration_x(0.0F);
        acceleration_x(0.0F);
        velocity_x(0.0F);
        velocity_y(0.0F);

        if (is_pressed(key_up) and !is_locked(key_up)) {
            release(key_up);
            m_next_state = state::Type::climb;
            return;
        }
        if (is_pressed(key_down) and !is_locked(key_down)) {
            release(key_down);
            m_next_state = m_saved_state;
            velocity_y(0.5F);
            return;
        }
        if (is_pressed(key_jump)) {
            sprite_is_leftward(!sprite_is_leftward());
            m_next_state = state::Type::wall_jump;
            reset_anim("jump");
        }
    }
}