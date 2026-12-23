module;
#include <string>

export module core.config.transform;
import core.transform;
import core.trait.transform;
import core.types;

export namespace transform {
    bool parse_config(const std::string& text, Trait* owner) {
        const std::size_t transform_label = text.find("Transform", 0);
        if (!owner or transform_label == std::string::npos or owner->transform() != -1) {
            //goto end_of_transform_block;
            return false;
        }

        if (text.find("{", transform_label) != std::string::npos) {
            const std::size_t transform_open = text.find("{", transform_label) + 1;

            cI32 id = transform::make();
            owner->transform(id);

            //console::log("entity ", entity::to_string(m_type), " camera add transform: ", m_transform, "\n");
            //camera::add_transform(m_transform);

            const std::size_t transform_close = text.find("\n}", transform_open);
            if (transform_close != std::string::npos) {
                const std::size_t velocity_limit_label = text.find("max_velocity", transform_open);
                std::size_t end_line = text.find("\n", velocity_limit_label);
                std::size_t velocity_limit_start = text.find("=", velocity_limit_label);
                if (velocity_limit_start < end_line) {
                    const std::size_t velocity_limit_open = text.find("{", velocity_limit_start);
                    const std::size_t velocity_limit_close = text.find("}", velocity_limit_start);

                    if (velocity_limit_open < end_line and velocity_limit_close < end_line) {
                        Vec2F max_velocity = {};
                        std::size_t value_0 = velocity_limit_open + 1;
                        while (text.at(value_0) == '	' or text.at(value_0) == ' ') ++value_0;
                        const std::size_t comma_0 = text.find(",", value_0);
                        if (comma_0 < end_line) {
                            max_velocity.x = std::stof(text.substr(value_0, comma_0 - value_0));
                        }
                        std::size_t value_1 = comma_0 + 1;
                        while (text.at(value_1) == '	' or text.at(value_1) == ' ') ++value_1;
                        std::size_t value_1_end = velocity_limit_close;
                        while (text.at(value_1_end) == '	' or text.at(value_1_end) == ' ') --value_1_end;

                        max_velocity.y = std::stof(text.substr(value_1, value_1_end - value_1));

                        transform::max_velocity(id, max_velocity);
                        transform::start_max_velocity(id, max_velocity);
                    }
                }

                const std::size_t acceleration_label = text.find("acceleration", transform_open);
                end_line = text.find("\n", acceleration_label);
                std::size_t acceleration_start = text.find("=", acceleration_label);
                if (acceleration_start < end_line) {
                    const std::size_t acceleration_open = text.find("{", acceleration_start);
                    const std::size_t acceleration_close = text.find("}", acceleration_start);

                    if (acceleration_open < end_line and acceleration_close < end_line) {
                        Vec2F acceleration = {};
                        std::size_t value_0 = acceleration_open + 1;
                        while (text.at(value_0) == '	' or text.at(value_0) == ' ') ++value_0;
                        const std::size_t comma_0 = text.find(",", value_0);
                        if (comma_0 < end_line) {
                            acceleration.x = std::stof(text.substr(value_0, comma_0 - value_0));
                        }
                        std::size_t value_1 = comma_0 + 1;
                        while (text.at(value_1) == '	' or text.at(value_1) == ' ') ++value_1;
                        std::size_t value_1_end = acceleration_close;
                        while (text.at(value_1_end) == '	' or text.at(value_1_end) == ' ') --value_1_end;

                        acceleration.y = std::stof(text.substr(value_1, value_1_end - value_1));

                        transform::acceleration(id, acceleration);
                        transform::start_acceleration(id, acceleration);
                    }
                }

                const std::size_t deceleration_label = text.find("deceleration", transform_open);
                end_line = text.find("\n", deceleration_label);
                std::size_t deceleration_start = text.find("=", deceleration_label);
                if (deceleration_start < end_line) {
                    const std::size_t deceleration_open = text.find("{", deceleration_start);
                    const std::size_t deceleration_close = text.find("}", deceleration_start);

                    if (deceleration_open < end_line and deceleration_close < end_line) {
                        Vec2F deceleration = {};

                        std::size_t value_0 = deceleration_open + 1;
                        while (text.at(value_0) == '	' or text.at(value_0) == ' ') ++value_0;
                        const std::size_t comma_0 = text.find(",", value_0);
                        if (comma_0 < end_line) {
                            deceleration.x = std::stof(text.substr(value_0, comma_0 - value_0));
                        }
                        std::size_t value_1 = comma_0 + 1;
                        while (text.at(value_1) == '	' or text.at(value_1) == ' ') ++value_1;
                        std::size_t value_1_end = deceleration_close;
                        while (text.at(value_1_end) == '	' or text.at(value_1_end) == ' ') --value_1_end;

                        deceleration.y = std::stof(text.substr(value_1, value_1_end - value_1));

                        transform::deceleration(id, deceleration);
                        transform::start_deceleration(id, deceleration);
                    }
                }

            }
        }
        return true;
    }
}