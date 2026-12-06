#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "core_module.hpp"
#include "core_event.hpp"
#include "core_event_queue.hpp"

#include <cstdint>
#include <string>
#include <stack>
#include <vector>

struct CoreState {
    std::vector<std::string> core_modules;
    std::vector<CoreEventQueueRegister> event_queues;
    std::string name, state_id;
};

struct CoreStateRegister {
    std::string name, description, state_id;
};

class CoreStateManager {
private:
	CoreStateRegister core_state_decl;
   	std::vector<CoreState> loaded_core_states;
	uint8_t loaded_core_state_index;
public:
    CoreStateManager();

    bool request_change_state(CoreEvent);
    CoreState curr_game_state();
};

#endif
