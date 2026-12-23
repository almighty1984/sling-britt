module app.game.entity.brick;
import core.console;
import app.game.aabb;

namespace entity {
    void Brick::collide_x(cAABBInfo our, cAABBInfo other) {
        if (!other.owner or is_dead()) return;
        if (time_left_colliding_with(other.owner) > 0) return;

        aabb::cName our_name = aabb::name(our.id);
        if (our_name == aabb::Name::bone) {
            return;
        }

        cType other_type = other.owner->type();
        
        aabb::cName other_name = aabb::name(other.id);        

        cVec2F our_UL       = aabb::UL(our.id);
        cVec2F our_DR       = aabb::DR(our.id);
        cVec2F our_center   = aabb::center(our.id);
        cVec2F our_velocity = velocity() + move_velocity();
        cVec2F our_extent   = { aabb::UR(our.id).x - aabb::UL(our.id).x, aabb::DL(our.id).y - aabb::UL(our.id).y };

        cVec2F other_UL = aabb::UL(other.id);
        cVec2F other_DR = aabb::DR(other.id);
        cVec2F other_center = aabb::center(other.id);
        cVec2F other_velocity = other.owner->velocity() + other.owner->move_velocity();
        state::cType other_state = other.owner->state();

        cF32 overlap_x = our_UL.x < other_UL.x ? our_DR.x - other_UL.x : -(other_DR.x - our_UL.x);

        if (is_carried()) {
            if (other_type == Type::spring_U) return;

            if (is_arch(other_type) or
                is_clip(other_type) or
                other_type == Type::brick or
                other_type == Type::bug
                ) {
                cF32 dist_UL = std::abs(our_center.x - other_UL.x);
                cF32 dist_DR = std::abs(our_center.x - other_DR.x);
                if (dist_UL > dist_DR) {
                    m_is_near_wall_L = true;
                    m_near_object_L = other.owner;
                } else {
                    m_is_near_wall_R = true;
                    m_near_object_R = other.owner;
                }
                return;
            }
            if (other_type == Type::frog) {
                other.owner->velocity_x(our_velocity.x * 0.5F);
                m_parent->velocity_x(other_velocity.x * 0.5F);
                if (other_center.x < our_center.x) {
                    if (other.owner->velocity().x > -0.2F) {
                        other.owner->velocity_x(-0.2F);
                    }
                }
                else {
                    if (other.owner->velocity().x < 0.2F) {
                        other.owner->velocity_x(0.2F);
                    }                    
                }

                if (m_parent->position().x < other_UL.x) {
                    if (m_parent->velocity().x > -0.2F) {
                        m_parent->velocity_x(-0.2F);
                    }
                }
                else {
                    if (m_parent->velocity().x < 0.2F) {
                        m_parent->velocity_x(0.2F);
                    }
                }
                //m_parent->velocity_x(-other.owner->velocity().x);
                //other.owner->position_add_x(-overlap_x);
                return;
            }
        }
        if (other.owner->is_carried()) {
            return;
        }

        if (m_parent and (m_state == state::Type::carried or m_next_state == state::Type::carried)) {
            if (is_clip(other_type) or
                other_type == Type::brick) {
                //console::log(class_name(), "::collide_x near: ", to_string(other_type), "\n");
                if (our_DR.x > other_DR.x) {
                    m_is_near_wall_L = true;
                }
                if (our_UL.x < other_UL.x) {
                    m_is_near_wall_R = true;
                }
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
                collide_y(our, other);
                break;
            }
            case Type::bee:
            case Type::bee_hive: {
                if (m_state == state::Type::tossed) {
                    other.owner->velocity_x(our_velocity.x * 0.2F);
                    other.owner->hurt(this);
                    velocity(our_velocity * 0.9F);
                    hurt(other.owner);
                }
                break;
            }
            case Type::brick: {
                if (m_state == state::Type::dead or other.owner->state() == state::Type::dead) return;
                if (our_DR.y - our_extent.y / 8.0F < other_UL.y or
                    our_UL.y + our_extent.y / 8.0F > other_DR.y) {
                    //if (m_state == state::Type::tossed) {
                        collide_y(our, other);
                    //}
                    return;
                }
                //move_velocity_x(0.0F);

                /*if ((other_velocity.x < 0.0F and m_is_near_wall_L) or
                    (other_velocity.x > 0.0F and m_is_near_wall_R)) {
                    other.owner->velocity_x(0.0F);
                    other.owner->move_velocity_x(0.0F);
                    return;
                }*/
                
                if (our_velocity.x < 0.0F and other.owner->is_near_wall_L()) {
                    m_is_near_wall_L = true;
                    velocity_x(0.0F);
                    move_velocity_x(0.0F);
                    return;
                }
                if (our_velocity.x > 0.0F and other.owner->is_near_wall_R()) {
                    m_is_near_wall_R = true;
                    velocity_x(0.0F);
                    move_velocity_x(0.0F);
                    return;
                }
                if (m_state == state::Type::tossed) {
                    console::log(class_name(), "::collide_x() vel y: ", our_velocity.y, "\n");
                    cVec2F hit_pos = { (other_UL.x < our_UL.x ? other_DR.x : other_UL.x) - our_extent.x / 2.0F,
                                       our_center.y - our_extent.y / 2.0F };

                    particle::spawn(this, particle::Type::hit, hit_pos, {});

                    other.owner->hurt(this);
                    m_next_state = state::Type::idle;
                    
                    velocity_x(-our_velocity.x * 0.2F);
                    velocity_y(our_velocity.y - 1.0F);

                    other.owner->velocity_x(our_velocity.x * 0.5F);                    
                    other.owner->velocity_y((our_velocity.y < 0.0F ? our_velocity.y : 0.0F) - 1.0F);

                    position_add_x(our_center.x < other_center.x ? -2.0F : 2.0F);
                }
                else {

                    position_add_x(-overlap_x * 0.5F);
                    other.owner->position_add_x(overlap_x * 0.5F);

                    //Vec2F relative_vel = our_velocity - other_velocity;
                    //velocity_x(-relative_vel.x / 2.0F);
                    //other.owner->velocity_x(relative_vel.x / 2.0F);

                    //console::log("relative vel: ", relative_vel.x, "\n");

                    //console::log("num inputs: ", other.owner->num_inputs(), " force_x: ", force_x, "\n");
                    //velocity_x(our_velocity.x * force_x);

                    //velocity_x(other_velocity.x * 0.5F);
                    //other.owner->velocity_x(our_velocity.x * 0.5F);

                    velocity_x(our_velocity.x * 0.5F + other_velocity.x * 0.5F);
                    other.owner->velocity_x(our_velocity.x * 0.5F + other_velocity.x * 0.5F);
                    if (std::abs(other_velocity.x) > std::abs(our_velocity.x)) {
                        ////    m_parent = nullptr;
                        //      //position_add_x(-overlap_x);
                            //velocity_x(our_velocity.x * 0.5F + other_velocity.x * 0.5F);

                              //F32 force_x = 1.0F / (num_inputs() + 1.0F);
                              //velocity_x(other_velocity.x * force_x);

                        //      //add_input(other.owner);
                        //      //add_inputs_from(other.owner);
                        ////}
                        ////if (std::abs(other_velocity.x) > std::abs(our_velocity.x)) {
                            //velocity_x(other_velocity.x * 0.7F + our_velocity.x * 0.1F);
                    } else if (std::abs(our_velocity.x) > std::abs(other_velocity.x)) {
                        //other.owner->velocity_x(our_velocity.x * 0.7F + other_velocity.x * 0.1F);
                    ////    //    other.owner->parent(nullptr);
                    ////    other.owner->position_add_x(-overlap_x);
                    ////    //other.owner->velocity_x(our_velocity.x * 0.5F + other_velocity.x * 0.1F);

                    ////    other.owner->add_input(this);
                    ////    other.owner->add_inputs_from(this);
                        //F32 force_x = 1.0F / (other.owner->num_inputs() + 1.0F);
                        //other.owner->velocity_x(our_velocity.x * force_x);
                    }
                }
                break;
            }
            case Type::bridge: {
                collide_y(our, other);
                break;
            }
            case Type::bug: {
                if (our_DR.y - our_extent.y / 8.0F < other_UL.y or
                    our_UL.y + our_extent.y / 8.0F > other_DR.y) return;

                if (m_state == state::Type::carried or other_state == state::Type::carried) return;
                //console::log(class_name(), "::collide_x bug\n");
                //position_add_x( -overlap_x );
                //move_velocity_x(0.0F);
                position_add_x(-overlap_x);
                //velocity_x(-velocity().x);
                if (m_state == state::Type::tossed) {
                    console::log(class_name(), "::collide_x() tossed -> hurt bug\n");

                    cVec2F hit_pos = { (other_UL.x < our_UL.x ? other_DR.x : other_UL.x) - our_extent.x / 2.0F,
                                       our_center.y - our_extent.y / 2.0F };

                    particle::spawn(this, particle::Type::hit, hit_pos, {});

                    other.owner->hurt(this);
                    //hurt(other.owner);
                    m_next_state = state::Type::idle;

                    velocity_x(-our_velocity.x * 0.2F);
                    velocity_y(our_velocity.y - 1.0F);

                    other.owner->velocity_x(our_velocity.x * 0.5F);
                    other.owner->velocity_y((our_velocity.y < 0.0F ? our_velocity.y : 0.0F) - 2.0F);

                    other.owner->position_add_y(-2.0F);
                    other.owner->is_on_ground(false);
                    other.owner->is_on_slope(false);
                    return;
                }
                /*if (other.owner->state() == state::Type::run) {
                    other.owner->velocity_x(velocity().x * -0.9F);
                    other.owner->move_velocity_x(0.0F);
                    sprite::is_leftward(other.owner->sprite(), !sprite::is_leftward(other.owner->sprite()));
                }*/

                //velocity_x(velocity().x * -0.9F);
                break;
            }

            case Type::clip_U: {
                position_y(other_UL.y - our_extent.y);
                break;
            }
            case Type::clip:
            case Type::clip_ledge:
            case Type::clip_ledge_L:
            case Type::clip_ledge_R:
            case Type::clip_ledge_L_50:
            case Type::clip_ledge_R_50:
            case Type::clip_L:
            case Type::clip_L_50:
            case Type::clip_R:
            case Type::clip_R_50:
            case Type::clip_LR:
            case Type::clip_LD:
            case Type::clip_RD:
            case Type::clip_LU:
            case Type::clip_RU: {
                if (our_velocity.x < 0.0F and 
                     (other_type == Type::clip_L or
                     other_type == Type::clip_LU or
                     other_type == Type::clip_L_50 or
                     other_type == Type::clip_ledge_L or
                     other_type == Type::clip_ledge_L_50 or
                     other_type == Type::clip_LD)
                    or
                    our_velocity.x > 0.0F and
                    (other_type == Type::clip_R or
                     other_type == Type::clip_RU or
                     other_type == Type::clip_R_50 or
                     other_type == Type::clip_ledge_R or
                     other_type == Type::clip_ledge_R_50 or
                     other_type == Type::clip_RD)
                    ) {
                    return;
                }
                if (our_DR.y < other_UL.y + 1.0F) return;
                if (other_type == Type::clip_LU or other_type == Type::clip_RU and m_is_on_ground) {                    
                    return;
                }

                if (our_velocity.x < 0.0F) {
                    m_is_near_wall_L = true;
                } else if (our_velocity.x > 0.0F) {
                    m_is_near_wall_R = true;
                }

                //console::log(class_name(), "::collide_x() ", to_string(other_type), " near wall: ", m_is_near_wall_L, " ", m_is_near_wall_R, "\n");

                position_add_x(-overlap_x);
                move_velocity_x(0.0F);

                if (m_state == state::Type::tossed) {
                    particle::spawn(this, particle::Type::hit, our_UL, {});
                    hurt(other.owner);
                    velocity_x(our_velocity.x * -0.5F);
                }
                else {
                    velocity_x(0.0F);
                }                
                break;
            }
            case Type::frog: {
                if (m_state == state::Type::tossed) {
                    position_add_x(-overlap_x);
                    hurt(other.owner);
                    other.owner->hurt(this);
                    velocity_x(our_velocity.x * -0.5F);
                    return;
                }
                if (our_DR.y < other_UL.y + 4.0F) return;

                position_add_x(-overlap_x);
                velocity_x(our_velocity.x * -0.9F);
                move_velocity_x(0.0F);                
                break;
            }
            case Type::mole: {
                if (other_state == state::Type::idle) return;

                if (m_time_in_state < 10) {
                    position_add_x(-overlap_x);
                    return;
                }
                if (m_state == state::Type::tossed and other.owner->state() != state::Type::idle) {
                    hurt(other.owner);
                }
                break;
            }
            case Type::particle_drop_blood:
            case Type::particle_drop_water: {
                add_child(other.owner);
                break;
            }
            //case Type::particle_melee: {
            //    //if (other.owner->state() == state::Type::carry) return;
            //
            //    if (other.owner->is_dead() or !other.owner->parent()) return;
            //    console::log(class_name(), "::collide_x() ", other_velocity.x, "\n");
            //
            //    //cObject* player = other.owner->parent();
            //    
            //    velocity(other_velocity / 4.0F + Vec2F{0.0F, -1.0F});
            //    hurt(other.owner);
            //    //other.owner->velocity_x(0.0F);
            //
            //    m_parent = nullptr;
            //    break;
            //}
            case Type::player: {                
                if (other_DR.y < our_UL.y + our_extent.y / 8.0F or
                    other_UL.y > our_DR.y - our_extent.y / 8.0F) {
                    //collide_y(our, other);
                    return;
                }
                if (other_state == state::Type::sling) {
                    velocity_x(-other.owner->rotation_speed());
                    hurt(other.owner);
                    return;
                }
                if (other_state == state::Type::swim) {
                    //console::log(class_name(), "::collide_x() swim player\n");
                    if ((other_velocity.x < 0.0F and m_is_near_wall_L) or
                        (other_velocity.x > 0.0F and m_is_near_wall_R)) {
                        velocity_x(0.0F);
                        other.owner->velocity_x(0.0F);
                        console::log(class_name(), "::collide_x() swim near wall\n");
                        return;
                    }
                    velocity_x(other_velocity.x);
                    other.owner->velocity_x(other_velocity.x * 0.9F);
                    position_add_x(-overlap_x);
                    if (other_velocity.y < 0.0F) {
                        velocity_y(other_velocity.y * 2.0F);
                        other.owner->velocity_y(other_velocity.y * 0.9F);
                    }
                    return;
                }
                if ((other_velocity.x < 0.0F and m_is_near_wall_L) or
                    (other_velocity.x > 0.0F and m_is_near_wall_R)) {
                    console::log(class_name(), "::collide_x() player ", m_is_near_wall_L, m_is_near_wall_R, "\n");
                    //other.owner->velocity_x(0.0F);
                    return;
                }
                if ((other_velocity.x < 0.0F and other_UL.x < our_UL.x) or
                    (other_velocity.x > 0.0F and other_DR.x > our_DR.x)) {
                    return;
                }
                //m_parent = nullptr;
                //velocity_x(other_velocity.x);

                //console::log(class_name(), "::collide_x() force y: ", m_force.y, "\n");
                

                //F32 div = (m_force.y == 0.0F ? 1.0F : m_force.y) / other.owner->strength();

                //console::log(class_name(), "::collide_x() other strength: ", other.owner->strength(), " ", div, "\n");
                velocity_x(other_velocity.x / ((m_force.y == 0.0F ? 1.0F : m_force.y) / other.owner->strength()));
                
                //position_add_x(-overlap_x);
                
                break;
            }
            case Type::slope_L_1x1:
            case Type::slope_R_1x1:
            case Type::slope_L_2x1_0:
            case Type::slope_L_2x1_1:
            case Type::slope_R_2x1_0:
            case Type::slope_R_2x1_1:
            case Type::spring_U: {
                collide_y(our, other);
                break;
            }            
            case Type::train_saw: {
                position_add_x(-overlap_x);
                cVec2F aabb_vel = aabb::velocity(other.id);
                velocity(other_velocity + aabb_vel * 0.5F - our_velocity * 0.5F);
                hurt(other.owner);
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