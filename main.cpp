#include <SDL2/SDL.h>
#include <map>
#include <string>
#include <iostream>

namespace jul {

typedef enum Parameter {
    debug
} parameter_t;

typedef std::map<jul::parameter_t, std::string> parameter_map_t;

int parseArguments(int argc, char** argv, jul::parameter_map_t &parameters) {
    int array_size = 0;
    if(argc > 1) {
        for(int i = 0; i < argc; i++) {
            if(std::string_view(argv[i]) == "-d") {
                parameters.insert({debug, ""});
                ++array_size;
            }
        }
    }
    return array_size;
}

}

int main(int argc, char** argv) {
    jul::parameter_map_t parameters;
    (void) parseArguments(argc, argv, parameters);
    return 0;
}
