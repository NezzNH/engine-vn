#ifndef CORE_MODULE_H
#define CORE_MODULE_H

#include <vector>
#include <memory>

#include "core_event.hpp"
#include "core_data_space.hpp"


struct CoreModuleRegister{
    std::vector<CoreEventRegister> module_incoming_events;
    std::vector<CoreEventRegister> module_outgoing_events;
    std::string name, description;
};

class CoreModule {
private:
    std::string module_id;
    uint64_t instance_id;

    CoreDataSpace* data_space_p;
    std::vector<CoreDataSpaceHeader> data_space_headers;

    std::vector<CoreEventContextIndex> incoming_events;
    std::vector<CoreEventContextIndex> outgoing_events;
    
    bool b_is_busy; //TODO async fields
    bool b_is_active;
public:
    CoreModule(std::string, uint64_t);
    CoreModule(std::string, CoreDataSpace*, uint64_t);

    bool is_subscribed_to_event(std::string) const;
    bool is_subscribed_to_event(CoreEvent&) const;

    void add_incoming_event_subscription(std::string);
    void add_outgoing_event_subscription(std::string);

    bool is_active() const;
    void activate_module();
    void deactivate_module();

    virtual std::unique_ptr<CoreEvent> hand_off_event_sync(CoreEvent&) = 0; //TODO will have to do std::unique_ptr<CoreEvent> return type

    //TODO async methods
    //virtual void hand_off_event_async(CoreEvent) = 0;
    //virtual void hand_off_event_async(CoreDataEvent) = 0;
    bool is_busy() const;

    std::vector<std::string> get_incoming_events() const;
    std::vector<std::string> get_outgoing_events() const;

    uint64_t get_instance_id() const;
    void set_instance_id(uint64_t);
};

#endif
