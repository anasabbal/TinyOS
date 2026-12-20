/* IMPLEMENTATION GUIDE — pipe.c
 * Goal: implement bounded byte-stream pipes shared by process descriptors. Define a pipe
 * object with ring buffer, reader/writer counts, lock and wait queues. Specify semantics:
 * empty read blocks while writers exist; EOF when all writers close; full write blocks
 * while readers exist; EPIPE when all readers close; define atomicity for small writes.
 * Connect pipe endpoints to VFS file operations and descriptor duplication/fork rules.
 * Wake sleepers after buffer state changes, but never hold the pipe lock across schedule.
 * Handle interruption/exit cleanup so reference counts reach zero. Keep IRQ usage out of
 * scope. Test wraparound, concurrent producer/consumer, EOF, broken pipe and buffer full.
 */
