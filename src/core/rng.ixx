export module core.rng;
import core.types;
import std;

std::default_random_engine s_rng_engine;

export namespace rng {
    void init() {
        s_rng_engine.seed(std::chrono::system_clock::now().time_since_epoch().count());
    }
    void seed(cU32 s) {
        s_rng_engine.seed(s);
    }
    I32 integer(cI32 min, cI32 max) {
        std::uniform_int_distribution<I32> dist(min, max);
        return dist(s_rng_engine);
    }
    F64 real(cF64 min, cF64 max) {
        std::uniform_real_distribution<F64> dist(min, max);
        return dist(s_rng_engine);
    }
}