# engineman

engineman is a WIP FIX engine, focusing on the tag=value encoding standard.
The focus of this project is learning about the FIX protocol alongside C++,
especially networking and concurrency.

## To-do

### 1. Tag-value encoding
- [x] Parse and encode tag=value messages
- [x] Add logging
- [x] Add unit tests for parsing and encoding
- [ ] Implement proper error handling for invalid and malformed fields
- [ ] Ensure validation handles empty and undersized inputs safely

### 2. FIX message construction and validation
- [ ] Introduce a proper FIX message representation
- [ ] Parse complete FIX messages (header, body and trailer) into a usable format
- [ ] Encode complete FIX messages
- [ ] Calculate and validate BodyLength
- [ ] Calculate and validate CheckSum
- [ ] Validate required fields, ordering and message structure
- [ ] Support repeating groups

### 3. TCP networking and transport
- [ ] Implement TCP connectivity
- [ ] Implement FIX message framing and buffering over TCP
- [ ] Handle partial reads, multiple messages per read and connection closure
- [ ] Implement a basic message sender and receiver
- [ ] Build example initiator and acceptor applications
- [ ] Establish communication between two local engineman instances
- [ ] Add integration tests for sending and receiving FIX messages

### 4. FIX session management
- [ ] Introduce a session abstraction
- [ ] Implement session identification (SenderCompID and TargetCompID)
- [ ] Implement session lifecycle and state management
- [ ] Implement Logon and Logout
- [ ] Implement sequence number management
- [ ] Implement Heartbeat and Test Request handling
- [ ] Implement Resend Request and Sequence Reset
- [ ] Implement message recovery and reconnection
- [ ] Handle invalid session messages and protocol violations

### 5. Simulated counterparty
- [ ] Build a simulated exchange as an example application using engineman
- [ ] Handle incoming New Order Single messages
- [ ] Implement Execution Report responses
- [ ] Simulate order acceptance, rejection, partial fills and full fills
- [ ] Implement Order Cancel Request handling
- [ ] Simulate response delays and connection failures
- [ ] Add end-to-end tests covering the order lifecycle

### 6. Concurrency
- [ ] Support multiple independent FIX sessions
- [ ] Introduce appropriate concurrency primitives
- [ ] Ensure thread-safe session and message handling
- [ ] Handle simultaneous connections and message processing
- [ ] Test session isolation and concurrent communication
- [ ] Test concurrent session failures and recovery