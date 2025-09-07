# Electronic Mail Service

The project implements an EMail service (some aspects of it from the requirement) using the Actor Model pattern. The source code is organized into 3 libraries: Common, Messages, and Accounts. Every library contains unit tests which are the main product of the project.

# Build & Run

The project uses CMake for build script generation. Makefile (as CMake target output) was used/tested by the author. Also, the solution run/tests were performed on Ubuntu 18.04. Basic development libraries and tools are needed for project compiling. So as Gtest (Gmain and Gmock too) is needed for the tests compiling. Project's product (unit tests) should be generated for every library and could be run as an executable.

# Design and implementation notes

The author tried to design and implement only the requirement mentioned in the assignment description (with some additional code to preserve some consistency), so the unit tests are implemented only for the requirements. To simplify the task an assumption on simultaneous creation off all actors was made (to avoid sending email addresses update). Also, for simplicity's sake, no 3rd party libraries were used (except the one for testing), which is the reason why some of the serializations were implemented in a pretty straightforward (dumb and obscured too) way. Some of the component implementations are missing (NetworkSender, ContactBook) since the generation of a test for a requirement could use mocked interfaces. Unfortunately, due to the lack of time from my side (~10h spent, so already overtime if compare to designed time), the unit test for the Accounts library doesn't check every single step of the message flow (only some major steps), so doesn't guarantee complete coverage for this requirements subset (just wanted to clarify that I'm aware of it)