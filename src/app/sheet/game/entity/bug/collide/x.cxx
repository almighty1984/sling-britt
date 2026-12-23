module app.game.entity.bug;
import app.game.aabb;
import core.console;
import core.sound;
import app.game.particle_spawn;

namespace entity {
    void Bug::collide_x(cAABBInfo our, cAABBInfo other) {
        if (is_dead() or !other.owner or other.owner->is_dead()) return;


        cVec2F our_UL     = aabb::UL(our.id);
        cVec2F our_DR     = aabb::DR(our.id);
        cVec2F our_center = aabb::center(our.id);
        cVec2F our_extent = { aabb::UR(our.id).x - aabb::UL(our.id).x, aabb::DL(our.id).y - aabb::UL(our.id).y };

        cType        other_type = other.owner->type();
        aabb::cName  other_name = aabb::name(other.id);
        state::cType other_state = other.owner->state();
        cVec2F       other_UL = aabb::UL(other.id);
        cVec2F       other_DR = aabb::DR(other.id);
        cVec2F       other_center = aabb::center(other.id);


        //if (is_clip(other_type) or
        //    (other_type == Type::brick and !other.owner->is_tossed() and other.owner->state() != state::Type::dead)) {
        //    //console::log(to_string(other_type), " has parent\n");
        //    if (our_DR.x > other_DR.x) {
        //        m_is_near_wall_L = true;
        //    }
        //    if (our_UL.x < other_UL.x) {
        //        m_is_near_wall_R = true;
        //    }
        //}

        if (m_state == state::Type::carried) {
            if (other_type == Type::spring_U) return;

            if (is_arch(other_type) or
                is_clip(other_type) or
                is_slope(other_type) or
                other_type == Type::brick or
                other_type == Type::bug
                ) {

                cF32 dist_UL = std::abs(our_center.x - other_UL.x);
                cF32 dist_DR = std::abs(our_center.x - other_DR.x);

                //console::log(class_name(), "::collide_x() dist: ", dist_UL, " ", dist_DR, "\n");

                if (dist_UL > dist_DR) {                    
                    m_is_near_wall_L = true;
                    m_near_object_L = other.owner;
                } else {
                    m_is_near_wall_R = true;
                    m_near_object_R = other.owner;
                }
                return;
            }
        }

        //console::log(class_name(), "::collide_x() ", to_string(other_type), "\n");

        cVec2F our_velocity = velocity();
        cVec2F other_velocity = other.owner->velocity();

        cF32 overlap_x = our_UL.x < other_UL.x ? our_DR.x - other_UL.x : -(other_DR.x - our_UL.x);
        //cF32 overlap_y = our_UL.y < other_UL.y ? our_DR.y - other_UL.y : -(other_DR.y - our_UL.y);


        if (m_state == state::Type::swim) {
            switch (other_type) {
            case Type::bug: {
                if (m_state == state::Type::swim and other.owner->state() == state::Type::swim) {
                    position_add_x(-overlap_x);
                    velocity_x(our_velocity.x * 0.5F + other_velocity.x * 0.5F);
                    other.owner->velocity_x(our_velocity.x * 0.5F + other_velocity.x * 0.5F);

                    force_x(force().x - overlap_x);
                }
                break;
            }
            case Type::clip_LU: {
                if (our_velocity.x > 0.0F) {
                    position_add_x(-overlap_x);
                    m_force.x = 0.0F;
                    velocity_x(our_velocity.x * -1.0F);
                }
                break;
            }
            case Type::clip_RU: {
                if (our_velocity.x < 0.0F) {
                    position_add_x(-overlap_x);
                    m_force.x = 0.0F;
                    velocity_x(our_velocity.x * -1.0F);
                }
                break;
            }
            case Type::clip_L:
            case Type::clip_L_50:            
            case Type::clip_R:
            case Type::clip_R_50:            
            case Type::clip_ledge:
            case Type::clip_ledge_L:
            case Type::clip_ledge_R:
            case Type::clip_ledge_L_50:
            case Type::clip_ledge_R_50: {
                position_add_x(-overlap_x);

                m_force.x = 0.0F;
                velocity_x(our_velocity.x * -1.0F);

                if (other_type == Type::clip_L or
                    other_type == Type::clip_L_50 or
                    other_type == Type::clip_ledge_L_50 or
                    (other_type == Type::clip_ledge and our_velocity.x > 0.0F)) {
                    if (our_UL.x < other_UL.x) {
                        if (velocity().x > -1.0F) {
                            velocity_x(-1.0F);
                        }
                    }
                } else if (other_type == Type::clip_R or
                    other_type == Type::clip_R_50 or
                    other_type == Type::clip_ledge_R_50 or
                    (other_type == Type::clip_ledge and our_velocity.x < 0.0F)) {
                    if (our_DR.x > other_DR.x) {
                        if (velocity().x < 1.0F) {
                            velocity_x(1.0F);
                        }
                    }
                }
                break;
            }
            }
            sprite_is_leftward(velocity().x < 0.0F);
            return;
        }

        if (m_state == state::Type::tossed and
            (is_arch(other_type) or
                other_type == Type::clip or
                ((other_type == Type::clip_L or other_type == Type::clip_LD or other_type == Type::clip_ledge_L or other_type == Type::clip_ledge_L_50) and our_velocity.x > 0.0F) or
                ((other_type == Type::clip_R or other_type == Type::clip_RD or other_type == Type::clip_ledge_R or other_type == Type::clip_ledge_R_50) and our_velocity.x < 0.0F) or
                other_type == Type::clip_ledge)) {
            console::log(class_name(), " collide_x() tossed ", to_string(other_type), "\n");
            if (!is_hurting()) {
                hurt(other.owner);
                //other.owner->hurt(this);
                //m_next_state = state::Type::hurt;

                position_add_x(-overlap_x);
                //velocity_x(other_velocity.x * 0.9F);
                //other.owner->velocity_x(our_velocity.x * 0.9F);
                //velocity_x(0.0F);
                velocity_x(our_velocity.x * -0.5F);
                velocity_y(our_velocity.y - 1.0F);

                cVec2F hit_pos = { (our_UL.x < other_UL.x ? other_UL.x : other_DR.x) - 8.0F,
                                   (our_UL.y < other_UL.y ? other_UL.y : other_DR.y) - 8.0F };

                particle::spawn(this, particle::Type::hit, hit_pos, {});

            }
            return;
        }


        switch (other_type) {
            case Type::arch_L_1x1:
            case Type::arch_L_2x1_0:
            case Type::arch_L_2x1_1:
            case Type::arch_R_1x1:
            case Type::arch_R_2x1_0:
            case Type::arch_R_2x1_1: {
                if (is_hurting()) return;
                console::log(class_name(), "::collide_x ", to_string(other_type), "\n");
                position_add_x(-overlap_x);
                if (std::abs(our_velocity.x - other_velocity.x) >= 2.0F) {

                    cVec2F hit_pos = { (our_UL.x < other_UL.x ? other_UL.x : other_DR.x) - 8.0F,
                                       (our_UL.y < other_UL.y ? other_UL.y : other_DR.y) - 8.0F };

                    velocity_x(velocity().x * -0.9F);
                    particle::spawn(this, particle::Type::hit, hit_pos, velocity());
                    hurt(other.owner);
                    return;
                }
                break;
            }
            case Type::bee:
            case Type::bee_hive: {
                if (m_state == state::Type::tossed) {
                    other.owner->velocity_x(our_velocity.x * 0.2F);
                    other.owner->hurt(this);
                    velocity_x(-our_velocity.x * 0.2F);
                    hurt(other.owner);
                }
                break;
            }
            case Type::bug: {
                position_add_x(-overlap_x);
                if (m_state == state::Type::upended or m_state == state::Type::bounce) {
                    if (other_state == state::Type::upended or other_state == state::Type::bounce) {
                        
                        //position_add_x(-overlap_x);
                        if (std::abs(our_velocity.x) > std::abs(other_velocity.x)) {
                            other.owner->velocity_x(our_velocity.x * 0.9F);
                        } else {
                            velocity_x(other_velocity.x * 0.9F);
                        }
                        return;
                    }
                }
                if (m_state == state::Type::tossed) {
                    cVec2F hit_pos = { (other_UL.x < our_UL.x ? other_DR.x : other_UL.x) - our_extent.x / 2.0F,
                                       our_center.y - our_extent.y / 2.0F };

                    particle::spawn(this, particle::Type::hit, hit_pos, {});


                    velocity_x(-our_velocity.x * 0.5F);
                    velocity_y((our_velocity.y < 0.0F ? our_velocity.y : 0.0F) - 2.0F);

                    //position_add_x(velocity().x);
                    position_add_x(-overlap_x);
                    
                    other.owner->velocity_x(our_velocity.x * 0.5F);
                    other.owner->velocity_y((our_velocity.y < 0.0F ? our_velocity.y : 0.0F) - 2.0F);

                    other.owner->position_add_y(-2.0F);
                    
                    other.owner->position_add_x(overlap_x);
                    //other.owner->position_add_x(other.owner->velocity().x);

                    other.owner->hurt(this);
                    m_next_state = state::Type::hurt;
                }
                else {
                    if (!is_hurting() and !other.owner->is_hurting()) {
                        velocity_x(our_velocity.x * -1.0F);
                        move_velocity_x(0.0F);
                        if (m_state == state::Type::walk) {
                            sprite_is_leftward(!sprite_is_leftward());
                        }
                    }
                }
                break;
            }
            case Type::brick: {
                if (other_state == state::Type::carried or other_state == state::Type::tossed) return;
            
                position_add_x(-overlap_x);

                console::log(class_name(), "::collide_x() brick, state: ", to_string(m_state), "\n");
                if (m_state == state::Type::walk and other_state == state::Type::idle) {
                    //console::log(class_name(), "::collide_x() brick turn\n");
                    velocity_x(our_velocity.x * -0.9F + other_velocity.x);
                    move_velocity_x(0.0F);
                    if (other_velocity.x == 0.0F) {
                        sprite_is_leftward(!sprite_is_leftward());
                    }
                    else {
                        sprite_is_leftward(other_velocity.x < 0.0F);
                    }
                    //time_left_colliding_with(other_type, 4);
                    other.owner->velocity_x(-other_velocity.x);
                    return;
                }

                if (m_state == state::Type::upended) {
                    position_add_x(-overlap_x * 0.5F);
                    other.owner->position_add_x(overlap_x * 0.5F);

                    velocity_x(our_velocity.x * 0.5F + other_velocity.x * 0.5F);
                    other.owner->velocity_x(our_velocity.x * 0.5F + other_velocity.x * 0.5F);
                    return;
                }

                if (m_state == state::Type::tossed) {
                    console::log(class_name(), "::collide_x() tossed -> hurt brick\n");
                    cVec2F hit_pos = { (other_UL.x < our_UL.x ? other_DR.x : other_UL.x) - our_extent.x / 2.0F,
                                       our_center.y - our_extent.y / 2.0F };

                    particle::spawn(this, particle::Type::hit, hit_pos, {});

                    //hurt(other.owner);
                    other.owner->hurt(this);
                    m_next_state = state::Type::hurt;

                    velocity_x(-our_velocity.x * 0.5F);
                    velocity_y(our_velocity.y - 2.0F);

                    other.owner->velocity_x(our_velocity.x * 0.2F);
                    other.owner->velocity_y(our_velocity.y - 2.0F);
                    return;
                }

                if (std::abs(other_velocity.x) >= 1.0F and other.owner->state() == state::Type::carried) {
                    velocity_x(other_velocity.x);
                    velocity_y(-2.0F);
                }
                break;
            }
            case Type::clip:
            case Type::clip_ledge:
            case Type::clip_ledge_L_50:
            case Type::clip_ledge_R_50: {
                if ((our_velocity.x < 0.0F and other_type == Type::clip_ledge_L_50) or
                    (our_velocity.x > 0.0F and other_type == Type::clip_ledge_R_50)) {
                    return;
                }
                if (our_DR.y > other_UL.y and our_DR.y - other_UL.y < 2.0F) return;
                //if ((velocity().x < 0.0F and !m_is_near_wall_L) or
                //    (velocity().x > 0.0F and !m_is_near_wall_R)) {
                position_add_x(-overlap_x);
                //}

                move_velocity_x(0.0F);
                //if (m_time_left_turning > 0 or !m_is_on_ground) return;

                if (m_state == state::Type::swim) {
                    console::log(class_name(), "::collide_x swim ", to_string(other_type), "\n");
                    m_force.x = 0.0F;
                    velocity_x(velocity().x * -0.9F);
                    if (our_UL.x < other_UL.x) {
                        if (velocity().x > -0.5F) {
                            velocity_x(-0.5F);
                        }
                    }
                    else if (our_DR.x > other_DR.x) {
                        if (velocity().x < 0.5F) {
                            velocity_x(0.5F);
                        }
                    }
                    return;
                }
            
                if (m_state == state::Type::upended) {
                    console::log(class_name(), "::collide_x velocity ", velocity().x, "\n");
                    if (our_velocity.x < 0.0F) {
                        m_is_near_wall_L = true;
                    }
                    else if (our_velocity.x > 0.0F) {
                        m_is_near_wall_R = true;
                    }
                    velocity_x(0.0F);
                }
                if (m_state == state::Type::walk) {
                    if (velocity().x < 0.0F) {
                        if (our_UL.x > other_UL.x) {
                            velocity_x(1.0F);
                            //position().x += 2.0F;
                            //m_time_left_turning = 30;
                        }
                    }
                    else if (velocity().x > 0.0F) {

                        if (our_UL.x < other_UL.x) {
                            velocity_x(-1.0F);
                            //position().x -= 2.0F;
                            //m_time_left_turning = 30;
                        }
                    }
                    sprite_is_leftward(velocity().x < 0.0F);
                }
                break;
            }
            case Type::clip_L:
            case Type::clip_L_50:
            case Type::clip_LD: {
                if (velocity().x + move_velocity().x < 0.0F) return;
                position_add_x(-overlap_x);
                move_velocity_x(0.0F);

                if (m_state == state::Type::swim) {
                    console::log(class_name(), "::collide_x swim ", to_string(other_type), "\n");
                                                
                    velocity_x(velocity().x * -0.9F);

                    m_force.x = 0.0F;
                    if (velocity().x > -0.5F) {
                        velocity_x(-0.5F);
                    }

                    return;
                }

                if (m_state == state::Type::tossed) {
                    velocity_x(velocity().x * -0.9F);
                    cVec2F hit_pos = { (our_UL.x < other_UL.x ? other_UL.x : other_DR.x) - 8.0F,
                                            (our_UL.y < other_UL.y ? other_UL.y : other_DR.y) - 8.0F };

                    particle::spawn(this, particle::Type::hit, hit_pos, {});
                    hurt(other.owner);
                    m_next_state = state::Type::hurt;
                    sound_position("melee", { hit_pos.x / 160.0F, hit_pos.y / 90.0F });
                    sound_play("melee");
                    return;
                }
                velocity_x(std::abs(velocity().x) * -1.0F);
                sprite_is_leftward(!sprite_is_leftward());
                break;
            }
            case Type::clip_R:
            case Type::clip_R_50:
            case Type::clip_RD: {
                if (velocity().x + move_velocity().x > 0.0F) return;

                position_add_x(-overlap_x);
                move_velocity_x(0.0F);

                if (m_state == state::Type::swim) {
                    console::log(class_name(), "::collide_x swim ", to_string(other_type), "\n");
                
                    m_force.x = 0.0F;

                    velocity_x(velocity().x * -0.9F);
                    m_force.x = 0.0F;
                    if (velocity().x < 0.5F) {
                        velocity_x(0.5F);
                    }
                    return;
                }

                if (m_state == state::Type::tossed) {
                    velocity_x(velocity().x * -0.9F);
                    cVec2F hit_pos = { (our_UL.x < other_UL.x ? other_UL.x : other_DR.x) - 8.0F,
                                       (our_UL.y < other_UL.y ? other_UL.y : other_DR.y) - 8.0F };
                    particle::spawn(this, particle::Type::hit, hit_pos, {});
                    hurt(other.owner);
                    m_next_state = state::Type::hurt;

                    sound_position("melee", { hit_pos.x / 160.0F, hit_pos.y / 90.0F });
                    sound_play("melee");
                    return;
                }
                velocity_x(std::abs(velocity().x) * 1.0F);
                sprite_is_leftward(!sprite_is_leftward());
                break;
            }
            case Type::frog: {
                position_add_x(-overlap_x);
                if (m_state == state::Type::tossed) {
                    cVec2F hit_pos = { (our_UL.x < other_UL.x ? other_UL.x : other_DR.x) - 8.0F,
                                       (our_UL.y < other_UL.y ? other_UL.y : other_DR.y) - 8.0F };

                    velocity_x(velocity().x * -0.9F);
                    particle::spawn(this, particle::Type::hit, hit_pos, velocity());
                    hurt(other.owner);
                    other.owner->hurt(this);
                    m_next_state = state::Type::hurt;

                    //velocity().y *= -1.0f;

                    sound_position("melee", { hit_pos.x / 160.0F, hit_pos.y / 90.0F });
                    sound_play("melee");
                    return;
                }
                break;
            }
            case Type::mole: {
                if (m_state == state::Type::swim and other.owner->state() == state::Type::swim) {                

                    position_add_x(-overlap_x);

                    velocity_x(-other_velocity.x * 0.5F);
                    //other.owner->velocity_x(our_velocity.x * 0.5F);

                    force_x(force().x - overlap_x);

                    /*if (force().x < 0.0F and other.owner->is_near_wall_L()) {
                        force_x(10.0F);
                        console::log("near L\n");
                    }
                    else if (force().x > 0.0F and other.owner->is_near_wall_R()) {
                        force_x(-10.0F);
                        console::log("near R\n");
                    }
                    else {
                        force_x(-other_velocity.x * 1.0F);
                        other.owner->force_x(our_velocity.x * 1.0F);
                    }*/
                }
                break;
            }        
            case Type::player: {
                if (m_parent == other.owner) return;
                //console::log("entity::Bug::collide_x player overlap_x: ", overlap_x, "\n");
                /*if (other_velocity.y > 3.0F) {
                    collide_y(our, other);
                    return;
                }*/
            
                if (m_state == state::Type::tossed) return;
                //console::log("aabb name: ", aabb::to_string(other_name), "\n");

                if (other_DR.y < our_UL.y + 4.0F) return;

                /*if (!m_is_near_wall_L and !m_is_near_wall_R) {
                    position_add_x(-overlap_x);
                    velocity_x(other_velocity.x);
                } else {
                    if (m_is_near_wall_L) {
                        other.owner->position_add({ 2.0F, 0.0F });
                        other.owner->velocity_x(2.0F);
                    } else if (m_is_near_wall_R) {
                        other.owner->position_add({ -2.0F, 0.0F });
                        other.owner->velocity_x(-2.0F);
                    }
                }*/

                if (other.owner->state() == state::Type::sling) {
                    velocity_x(-other.owner->rotation_speed() * 0.5F);
                    hurt(other.owner);
                    return;
                }

                if ((other_velocity.x < 0.0F and m_is_near_wall_L) or
                    (other_velocity.x > 0.0F and m_is_near_wall_R)) {
                    other.owner->velocity_x(-other_velocity.x);
                    other.owner->velocity_y(-2.0F);
                    return;
                }

                position_add_x(-overlap_x);
            
                if (m_state == state::Type::upended or m_state == state::Type::bounce) {
                    velocity_x(other_velocity.x);
                    other.owner->position_add_x(overlap_x);                
                }
                else if (m_state == state::Type::walk) {
                    bool prev_is_left = sprite::is_leftward(m_sprite);

                    cVec2F vel_sum = our_velocity + other_velocity;

                    bool is_left = -vel_sum.x < 0.0F;

                    console::log(class_name(), "::collide_x() player velocity sum: ", vel_sum.x, "\n");

                    if ((vel_sum.x <= 0.1F and !sprite_is_leftward()) or other.owner->is_near_wall_R()) {
                        sprite_is_leftward(true);
                        velocity_x(-1.0F);
                        velocity_y(-1.0F);
                        other.owner->velocity_x(velocity().x * -0.9F);
                    }
                    else if ((vel_sum.x >= -0.1F and sprite_is_leftward()) or other.owner->is_near_wall_L()) {
                        sprite_is_leftward(false);
                        velocity_x(1.0F);
                        velocity_y(-1.0F);
                        other.owner->velocity_x(velocity().x * -0.9F);
                    }
                    else {
                        if (prev_is_left and velocity().x > 0.0F or !prev_is_left and velocity().x < 0.0F) {
                            sprite_is_leftward(!sprite_is_leftward());
                        }                        
                        other.owner->velocity_x(other.owner->velocity().x * -0.9F + our_velocity.x * 2.0F);
                        other.owner->velocity_y(-1.0F);                        
                    }
                }
                break;
            }
            case Type::slope_L_1x1: {
                //if (our_DR.y > other_DR.y) return;

                //velocity_y(-velocity().x;
                position_add({ 0.0F, -velocity().x });
                /*if (velocity().x > max_velocity().x * 0.7F) {
                    velocity_x(max_velocity().x * 0.7F;
                }*/
                m_is_on_ground = true;
                m_is_on_slope = true;
                break;
            }
            case Type::slope_R_1x1: {
                //if (our_DR.y > other_DR.y) return;

                //velocity_y(velocity().x);
                position_add({ 0.0F, velocity().x });
                /*if (velocity().x < -max_velocity().x * 0.7F) {
                    velocity_x(-max_velocity().x * 0.7F;
                }*/
                m_is_on_ground = true;
                m_is_on_slope = true;
                break;
            }
            case Type::slope_L_2x1_0:
            case Type::slope_L_2x1_1: {
                move_velocity({});
                if (velocity().x > 0.0F) {
                    velocity_y(-velocity().x / 2.0F);
                }
                m_is_on_ground = true;
                m_is_on_slope = true;
                break;
            }
            case Type::slope_R_2x1_0:
            case Type::slope_R_2x1_1: {
                move_velocity({});
                if (velocity().x < 0.0F) {
                    velocity_y(velocity().x / 2.0F);
                }
                m_is_on_ground = true;
                m_is_on_slope = true;
                break;
            }
            case Type::spring_U: {
                collide_y(our, other);
                break;
            }
            case Type::train_saw: {
                position_add_x(-overlap_x);
                cVec2F aabb_vel = aabb::velocity(other.id);
                velocity(other_velocity + aabb_vel - our_velocity);
                console::log(class_name(), "::collide_x() time left alive: ", other.owner->time_left_alive(), "\n");
                if (other.owner->time_left_alive() > 0) {
                    hurt(other.owner);
                } else {
                    health_amount_add(-4.0F);
                }                
                break;
            }
            case Type::water_line_L:
            case Type::water_line_R:
            case Type::water_line: {
                collide_y(our, other);
                break;
            }
            default: break;
        }
    }
}