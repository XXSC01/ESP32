#pragma once
#include <Arduino.h>
#include "config.h"

// One pending call message in the FIFO queue.
struct BellItem {
    uint32_t seq = 0;          // monotonic sequence number, persisted across reboot
    String   source;           // who rang (desk, kitchen, remote host, ...)
    String   text;             // short message attached to the call
    uint32_t createdMs = 0;    // millis() timestamp at enqueue time
    bool     valid = false;
};

// Owns the pending FIFO queue. Acknowledging the head item removes it from
// the queue; the queue itself holds only pending (unconfirmed) calls.
class BellQueue {
public:
    void     begin(uint32_t startSeq);
    // Enqueue a message. Returns the assigned sequence number, or 0 when the
    // queue is full.
    uint32_t enqueue(const String& source, const String& text);
    // Acknowledge (remove) the head item. Returns false when the queue is empty.
    bool     acknowledgeCurrent();
    // Acknowledge the item carrying a specific sequence number.
    bool     acknowledgeBySeq(uint32_t seq);
    int      pendingCount() const;
    int      capacity() const;
    const BellItem* current() const;
    const BellItem* itemAt(int i) const;
    uint32_t lastSeq() const;
    // JSON array of pending items for the /queue endpoint.
    String   queueJson() const;
    // Compact status object merged into the device status payload.
    String   queueStatusJson() const;

private:
    BellItem items_[CB_QUEUE_SIZE];
    uint32_t nextSeq_ = 1;
    int      head_ = 0;
    int      count_ = 0;
    int      indexOfSeq(uint32_t seq) const;
    String   truncate(const String& in, size_t maxLen) const;
};
