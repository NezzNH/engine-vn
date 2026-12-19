#include "main.hpp"

int main() {

    /*
        MVP is:
        1. Invoke three modules:
            One sends an update signal
            One increments an integer
            One displays the integer's value when updated
        2. Send 20 events, incrementing the number from 0 to n
        3. Graciously exit the program

        Detailed steps required for each MVP clause:
        For invoking the three modules:
            Set up a core module registry in the core.
            The core module registry must contain:
                The list of all module_type_IDs that the core knows what to do with
                Each module_type_ID has a set of incoming and outgoing events
            
            Set up a core state that runs the program.
            The core state must contain:
                An appropriate amount of queues for the modules
                Valid queue subscriptions so module events are passed accordingly
        
        For sending the events:
            Appropriate synchronous control flow:
                1. Upon finishing set-up (applying a core state), the initial module is called (or an initializing event is sent).
                2. The control flow is handed off to the module, by calling it from the running Core loop function
                3. The module completes work, and returns a CoreEvent
                4. The core loop function gets the CoreEvent, calls RouteEvent and the Event is sent to the appropriate Queue
                5. The Queue checks for valid modules, then step 2 repeats, until a terminate program event is sent
                    OR
                   A change state event is sent
        
        For graciously exiting the program:
            Clean up all objects, (serialize if possible any information in the data_spaces), and close.
    */

	/*
	 *	After a bunch more refactoring, the startup procedure should look like this:
	 *
	 *	Registering modules is first priority. They carry with them the totality of all events possible in the current running program.
	 *	Modules can either be dynamically linked (probably going to be the norm for most modules that do hardware-facing stuff, though certain frameworks exist
	 *	to take care of that on their end already... why am i doing this project in the first place?
	 *
	 *	The statically defined modules (a majority of modules in the beginning of this project's existance, I'm sure) will be declared using a static
	 *	declaration list which I add to myself.
	 *
	 *	Dynamically linked modules take the form of .dll files on Windows, or .so files on Linux. These will likely be handled using a list of file locations
	 *	in which module .dlls can be found, and after scanning and explictly loading them, the rest should work the same (memory management may be slightly diff)
	 *
	 *	As for how the modules should then be created, I'm guessing some kind of factory design pattern will do good here. Since all objects are of the Base Class
	 *	CoreModule, I'm guessing it'll be a static (in the case of static modules) or dynamic (in the case of dynamic modules) list of constructors. This is
	 *	on top of the already existing Core CoreModule registry of all possible modules.
	 *
	 *	Then, the states load. I'm thinking the approach will be the same here, where statically defined States are supplied as a static list which is defined at
	 *	compile time, and a dynamic list which has to be scanned in at runtime from some project folder or such (specifics about project management systems are
	 *	to be determined later, idk right now). After this, the states are checked for unknown modules or events, in which case states are either ommited
	 *	, fallen back to some default states, or the program fails (if I'm being honest, probably that last one).
	 *
	 *	After this, the state is scanned for an initial state, and the initial state is instantiated as the current running state of the program. This is, of course
	 *	the Core's responsiblity, and should be handled by some CoreStateManager or some such. After that, the main running loop can begin, whose synchronous form
	 *	is rather simple.
	 *
	 *	Changes from the last time i wrote this are actually VALID polymorphism (not technically the whole story, event handling is different per event type, but it
	 *	is polymorphic in the sense of enqueuing, dequeueing and general transportation and management within the program.)
	 *
	 *	That's all I'm bothering the write for now. It should cover the new startup procedure nicely. Why is main() a giant wall of text? Good question.
	 *
	 *
	 * */
}
