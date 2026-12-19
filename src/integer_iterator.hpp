#ifndef INTEGER_ITERATOR_H
#define INTEGER_ITERATOR_H

#include "core_module.hpp"

#include <cstdint>

/*
    this serves as an example for MVP, refer to main.cpp for what that actually is

    its a very simple module, and probably not useful for the final product
*/

class IntegerIterator : public CoreModule {
private:
    uint64_t the_integer; //TODO make this only a local copy of a CoreDataSpace reserved value
    void integer_increment();
public:
    IntegerIterator();

    std::unique_ptr<CoreEvent> hand_off_event_sync(CoreEvent&) override;

    //void hand_off_event_async(CoreEvent) override;
    //void hand_off_event_async(CoreDataEvent) override;
};

#endif
