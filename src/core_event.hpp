#ifndef CORE_EVENT_H
#define CORE_EVENT_H

#include <vector>
#include <string>

//TODO since its important to have polymorphism between CoreEvent and CoreDataEvent (and even potentially future types)
//in the coming commits i'll change how CoreEvents are handled in CoreModule interfaces. namely, this means
//adding a flag that denotes whether the event itself is a CoreDataEvent, CoreEvent or another type inside baseclass
//and making sure to handle all CoreEvent variants with a pointer or reference to the base class, and simply check the
//flag when being sent into an interface. This respects polymorphism and will lead to a simpler interface for all
//objects that have to deal with events in any way. Also, it allows extensibility of CoreEvent types (like perhaps
//a type that contains a specific instance_id where a module with exactly that instance_id will be the only
//acceptable recipient)

enum class CoreEventType {
	SIMPLE,
	DATA
}; //can declare more here when needed
 
struct CoreEvent {
    std::string context_id, event_id;
    CoreEventType type = CoreEventType::SIMPLE;
};

struct CoreDataEvent : CoreEvent {
    std::string data_section_id, data_type_id;
    CoreEventType type = CoreEventType::DATA;
};

struct CoreEventRegister {
    CoreEvent event; //TODO this will have to be some kind of polymorphic capable piece of code
    std::string description;
};

struct CoreEventContext {
    std::vector<CoreEvent> event;
    std::string context_id;
};

struct CoreEventContextIndex {
    std::vector<std::string> event_ids;
    std::string context_id;
};

std::string get_context_of_event(std::string);
std::string get_name_of_event(std::string);

#endif
