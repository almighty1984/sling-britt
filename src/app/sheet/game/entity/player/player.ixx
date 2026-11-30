export module app.game.entity.player;
import app.config;
import app.game.anim;
import app.game.aabb;
import core.console;
import app.game.health;
import core.trait.input;
import core.random;
import core.sound;
import core.sprite;
import app.game.entity;
import app.game.particle_spawn;
import core.types;


export namespace entity {
    class Player : public Object,
                   public input::Trait {
    private:
        start::Type m_next_level = start::Type::center;
        start::Info m_next_start = { start::Type::center, 0 };

        bool m_is_to_save = false;

        U8 m_time_left_until_down_thrust = 0, m_time_until_down_thrust = 16,
           m_time_left_hitting_ground    = 0, m_time_to_hit_ground     = 20,
           m_time_left_holding_jump      = 0, m_time_to_hold_jump      = 10,
           m_time_to_wall_jump           = 8,
           m_time_left_jump_again        = 0, m_time_to_jump_again     =  8,
           m_time_left_lever             = 0, m_time_to_lever          = 10,
           m_time_left_melee             = 0, m_time_to_melee          =  8,
           m_time_left_skidding          = 0, m_time_to_skid           = 20,
           m_time_sliding_ground         = 0;

        bool m_is_down_thrusting = false,
             m_is_sliding_ground = false,
             m_is_hovering       = false;

        Vec2F m_ground_max_velocity = { 2.0F, 4.0F };
        Vec2F m_sling_max_velocity  = { 3.5F, 5.0F };

        Vec2F m_slide_ground_min_velocity = { 1.4F, 0.0F };

        I32 m_sling_shot_sprite    = -1,
            m_sling_shot_bg_sprite = -1,
            m_target_sprite        = -1;

        I32 m_target_anim = -1;

    public:        
        input::Key key_up     = input::Key::up,
                   key_down   = input::Key::down,
                   key_left   = input::Key::left,
                   key_right  = input::Key::right,
                   key_jump   = input::Key::x,
                   key_melee  = input::Key::c,
                   key_sprint = input::Key::z,
                   key_shoot  = input::Key::space;

        Player();
        ~Player();

        //const char* class_name() override { return "entity::\033[0;95mPlayer\033[0m"; }
        const char* class_name() override { return "entity::Player"; }
                        
        void collide_x(aabb::cInfo our, aabb::cInfo other) override;
        void collide_y(aabb::cInfo our, aabb::cInfo other) override;
                
        start::cType next_level() const { return m_next_level; }
        start::cInfo next_start() const { return m_next_start; }

        bool is_to_save() const { return m_is_to_save; }    void is_to_save(bool q) { m_is_to_save = q; }

        bool hurt(Object* culprit) override;
        void interact(Object* object) override;

        void spawn_down_thrust(cVec2F position, cVec2F vel_L, cVec2F vel_R);

        void state_carry(cF32 dt)      override;
        void state_climb(cF32 dt)      override;
        void state_dead(cF32 dt)       override;
        void state_dive(cF32 dt)       override;
        void state_duck(cF32 dt)       override;
        void state_ledge(cF32 dt)      override;
        void state_run(cF32 dt)        override;
        void state_swim(cF32 dt)       override;
        void state_shoot(cF32 dt)      override;
        void state_sling(cF32 dt)      override;
        void state_wall_slide(cF32 dt) override;
        void state_wall_jump(cF32 dt)  override;

        void update(cF32 dt) override;

        //void draw(std::unique_ptr<Window>& window) override {
        //    sprite::draw(window, m_sling_shot_bg_sprite);
        //    Object::draw(window);
        //    sprite::draw(window, m_sling_shot_sprite);
        //    sprite::draw(window, m_target_sprite);
        //}


        void jump() {
            console::log(class_name(), "::jump() ", (int)m_num_jumps, "\n");
            lock(key_jump);
            m_time_left_jump_again = m_time_to_jump_again;
            m_is_on_ground = false;
            m_is_on_slope = false;
            m_is_hovering = false;
            m_is_sliding_ground = false;
            m_time_left_holding_jump = m_time_to_hold_jump;
            
            m_time_left_rising = 0;
            
            position_add({ 0.0F, -2.0F });

            F32 pitch = random::real_number(-0.02F, 0.02F);

            ++m_num_jumps;
            if (m_state == state::Type::carry) {
                m_num_jumps = 1;
            }
            if (m_num_jumps == 3) {
                m_num_jumps = 0;
                m_time_left_skidding = 0;
                velocity_y(-3.0F);
                reset_anim("jump_spin");
                pitch += 1.122454545454545F;
            } else {
                if (m_num_jumps == 2) {
                    velocity_y(-2.2F);
                    reset_anim("jump");
                    pitch += 1.059454545454545F;
                } else {
                    velocity_y(-2.0F);
                    reset_anim("jump");
                    pitch += 1.0F;
                }
                if (m_time_left_skidding > 0) {
                    m_time_left_skidding = 0;
                    reset_anim("jump_skid");
                }
            }
            sound_pitch("jump", pitch);
            sound_position("jump", { (position().x + 8.0F) / (app::config::extent().x / 2.0F),
                                     (position().y + 8.0F) / (app::config::extent().y / 2.0F) });
            sound_play("jump");
        }

        void melee() {
            if (m_time_left_melee > 0) return;

            m_time_left_melee = m_time_to_melee;
            reset_anim("melee");
            Vec2F p_vel = { sprite_is_leftward() ? -2.0F : 2.0F, 0.0F };
            if (m_is_on_slope and m_near_object_D) {
                switch (m_near_object_D->type()) {
                case Type::bridge: {
                    cF32 diff_y = m_near_object_D->position_on_level().y - m_near_object_D->start_position_on_level().y;
                    console::log(class_name(), "::melee() diff y: ", diff_y, "\n");
                    break;
                }
                case Type::slope_L_1x1:
                    p_vel.y = sprite_is_leftward() ? 1.0F : -1.0F;
                    break;
                case Type::slope_L_2x1_0:
                case Type::slope_L_2x1_1:
                    p_vel.y = sprite_is_leftward() ? 0.5F : -0.5F;
                    break;
                case Type::slope_R_1x1:
                    p_vel.y = sprite_is_leftward() ? -1.0F : 1.0F;
                    break;
                case Type::slope_R_2x1_0:
                case Type::slope_R_2x1_1:
                    p_vel.y = sprite_is_leftward() ? -0.5F : 0.5F;
                    break;
                }
            }
            Vec2F move_vel = sum_velocity();
            if ((p_vel.x < 0.0F and move_vel.x > 0.0F) or
                (p_vel.x > 0.0F and move_vel.x < 0.0F)) {
                move_vel.x *= 0.5F;
            }

            particle::spawn({ .parent = this,
                                .type = particle::Type::melee,
                                .position = position() + Vec2F{ sprite_is_leftward() ? -8.0F : 14.0F, 0.0F } + move_vel + p_vel,
                                .velocity = move_vel + p_vel,
                                .state = state::Type::idle
                            });
        }
    };
}