# engineman

engineman is a WIP FIX engine, focusing on the tag=value encoding standard.
The focus of this project is learning about the FIX protocol alongside C++,
especially networking and concurrency.

## To-do:
- [x] Parse and encode tag=value messages
- [x] Add logging
- [x] Add unit tests for parsing and encoding
- [ ] Add proper error handling for invalid / malformed tags
- [ ] Check tags are unique in session and application message fields
- [ ] Parse complete messages (into usable format)
- [ ] Encode complete messages (easily)
- [ ] Manage a session
- [ ] Add networking
- [ ] Add concurrency
- [ ] Optimize
- [ ] Benchmark
