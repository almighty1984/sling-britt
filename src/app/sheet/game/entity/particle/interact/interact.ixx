export module app.game.entity.particle.interact;
import app.game.entity;
import app.game.entity.particle;
import app.game.aabb;
import app.game.trait.aabb;
import core.console;
import core.types;
import std;

export namespace entity {
    class ParticleInteract : public Particle {
    public:
        ParticleInteract() {
            m_type = Type::particle_interact;
        }
        const char* class_name() override { return "entity::ParticleInteract"; }
        void collide_x(cAABBInfo our, cAABBInfo other) override {
            if (!m_parent or m_parent == other.owner) return;

            cVec2F our_UL = aabb::UL(our.id);
            cVec2F our_DR = aabb::DR(our.id);
            cVec2F other_UL = aabb::UL(other.id);
            cVec2F other_DR = aabb::DR(other.id);

            cType other_type = other.owner->type();
            aabb::cName   other_name = aabb::name(other.id);

            cF32 overlap_x = our_UL.x < other_UL.x ? our_DR.x - other_UL.x : -(other_DR.x - our_UL.x);

            cI32 parent_aabb = m_parent->aabb(aabb::Name::body);
            cVec2F parent_DR = aabb::DR(parent_aabb);

            switch (other_type) {
                case Type::clip_ledge:
                case Type::clip_ledge_L:
                case Type::clip_ledge_R:
                case Type::clip_ledge_L_50:
                case Type::clip_ledge_R_50: {
                    //console::log("parent_DR.y: ", parent_DR.y, " other_UL.y: ", other_UL.y, "\n");
                    if (parent_DR.y <= other_UL.y + 1.0F) return;
                    //if (our_UL.y )
                    //if (m_parent->state() != state::Type::ledge) return;
                    //if (!m_parent->is_on_ground() or our_DR.y < other_DR.y or our_UL.y > other_UL.y) return;
                    m_parent->interact(other.owner);
                    break;
                }
                case Type::trigger_lever_off:
                case Type::trigger_lever_on:
                case Type::trigger_lever_off_ccw:
                case Type::trigger_lever_on_ccw: {
                    if (!m_parent->is_on_ground() and !m_parent->is_on_slope()) return;
                    //console::log(class_name(), "::collide_x() ", to_string(other.owner->type()), "\n");
                    //m_is_to_erase = true;
                    //console::log("ParticleInteract::collide_x: ", to_string(other_type), "\n");
                    m_parent->interact(other.owner);
                    break;
                }
                case Type::brick:
                case Type::bug: {
                    m_is_to_erase = true;
                    m_parent->interact(other.owner);
                    break;
                }
                default: break;
            }
        }
        void collide_y(cAABBInfo our, cAABBInfo other) override {
            collide_x(our, other);
        }
    };
}