module app.game.entity.particle.down_thrust;
import app.config;
import app.game.particle_spawn;

namespace entity {
    void ParticleDownThrust::collide_x(cAABBInfo our, cAABBInfo other) {
        if (is_dead() or !m_parent or m_parent == other.owner or other.owner->is_dead()) return;

        cVec2F our_UL = aabb::UL(our.id);
        cVec2F our_DR = aabb::DR(our.id);
        cVec2F our_center = aabb::center(our.id);
        cVec2F other_UL = aabb::UL(other.id);
        cVec2F other_DR = aabb::DR(other.id);
        cVec2F other_center = aabb::center(other.id);

        cType other_type = other.owner->type();
        state::cType other_state = other.owner->state();

        cVec2F our_velocity = velocity();
        cVec2F other_velocity = other.owner->velocity();

        if (other_type == Type::particle_down_thrust) return;

        //console::log("type: ", to_string(other_type), "\n");

        switch (other_type) {
            case Type::bug:
            case Type::frog:
            case Type::mole: {
                if (is_hurting() or is_dead() or !other.owner->is_on_ground()) return;
                m_time_left_hurt = 100;
                console::log("time left: ", m_time_left_alive, " ", m_time_left_dead, "\n");

                if (other.owner->is_hurting()) return;

                if (other_type == Type::mole and other_state == state::Type::dive) return;

                //cF32 our_w = our_DR.x - our_UL.x;
                //cF32 our_h = our_DR.y - our_UL.y;
                //
                //cF32 other_w = other_DR.x - other_UL.x;
                //cF32 other_h = other_DR.y - other_UL.y;
                //
                //cVec2F our_mid_point = position() + Vec2F{ our_w / 2.0F, our_h / 2.0F };
                //cVec2F other_mid_point = other.owner->position() + Vec2F{ other_w / 2.0F, other_h / 2.0F };
                //
                //cVec2F hit_pos = Vec2F(our_mid_point + other_mid_point) / 2.0F - Vec2F{ our_w / 2.0F, our_h / 2.0F };
                cVec2F hit_pos = other_center - Vec2F{8.0F, 8.0F};

                other.owner->hurt(this);
                //velocity({});
                //m_time_left_alive = 0;
                //m_time_left_dead = m_config.time_to_be_dead();

                sound_position("melee", { hit_pos.x - app::config::extent().x / 2.0F,
                                          hit_pos.y - app::config::extent().y / 2.0F });
                sound_play("melee");


                particle::spawn(this, particle::Type::hit, hit_pos, {});
                //particle::spawn({ this, particle::Type::hit, position(), {} });

                //other.owner->time_left_colliding_with(Type::player, 10);
                break;
            }
            case Type::particle_brick: {
                //console::log(class_name(), "::collide_x() particle_brick vel: ", our_velocity.x, " ", our_velocity.y, "\n");
                //other.owner->collide_y(other, our);
                break;
            }
            case Type::clip:
            case Type::clip_U:
            case Type::clip_U_50:
            case Type::clip_UD:
            case Type::slope_U: {
                velocity_y(0.0F);
                break;
            }
            case Type::clip_L:
            case Type::clip_ledge_L:
            case Type::clip_ledge_L_50: {
                if (our_DR.y > other_DR.y) {
                    if (our_velocity.x < 0.0F and our_UL.x < other_UL.x) {
                        velocity_x(0.0F);
                    }
                }
            }            
            case Type::clip_R:
            case Type::clip_ledge_R:
            case Type::clip_ledge_R_50: {
                if (our_DR.y > other_DR.y) {
                    if (our_velocity.x > 0.0F and our_DR.x > other_DR.x) {
                        velocity_x(0.0F);
                    }
                }
                break;
            }
            case Type::clip_ledge: {
                if (our_DR.y > other_DR.y) {
                    if ((our_velocity.x < 0.0F and our_UL.x < other_UL.x) or
                        (our_velocity.x > 0.0F and our_UL.x > other_UL.x)) {
                        velocity_x(0.0F);
                    }
                }
                break;
            }
            case Type::slope_L_1x1: {
                velocity_y(-our_velocity.x);
                break;
            }
            case Type::slope_R_1x1: {
                velocity_y(our_velocity.x);
                break;
            }
            case Type::slope_L_2x1_0:
            case Type::slope_L_2x1_1: {
                velocity_y(-our_velocity.x / 2.0F);
                break;
            }
            case Type::slope_R_2x1_0:
            case Type::slope_R_2x1_1: {
                velocity_y(our_velocity.x / 2.0F);
                break;
            }
            default: break;
        }
    }
}