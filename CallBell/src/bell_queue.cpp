#include "bell_queue.h"

void BellQueue::begin(uint32_t startSeq) {
    nextSeq_ = startSeq == 0 ? 1 : startSeq + 1;
    head_ = 0;
    count_ = 0;
    for (int i = 0; i < CB_QUEUE_SIZE; ++i) {
        items_[i] = BellItem();
    }
}

String BellQueue::truncate(const String& in, size_t maxLen) const {
    String out = in;
    if (out.length() > maxLen) out = out.substring(0, maxLen);
    return out;
}

uint32_t BellQueue::enqueue(const String& source, const String& text) {
    if (count_ >= CB_QUEUE_SIZE) return 0;
    int slot = (head_ + count_) % CB_QUEUE_SIZE;
    BellItem& item = items_[slot];
    item.seq = nextSeq_++;
    item.source = truncate(source.length() ? source : "desk", CB_SOURCE_LEN);
    item.text = truncate(text.length() ? text : "call", CB_TEXT_LEN);
    item.createdMs = millis();
    item.valid = true;
    ++count_;
    return item.seq;
}

bool BellQueue::acknowledgeCurrent() {
    if (count_ == 0) return false;
    items_[head_] = BellItem();
    head_ = (head_ + 1) % CB_QUEUE_SIZE;
    --count_;
    return true;
}

int BellQueue::indexOfSeq(uint32_t seq) const {
    for (int i = 0; i < count_; ++i) {
        int slot = (head_ + i) % CB_QUEUE_SIZE;
        if (items_[slot].valid && items_[slot].seq == seq) return slot;
    }
    return -1;
}

bool BellQueue::acknowledgeBySeq(uint32_t seq) {
    int slot = indexOfSeq(seq);
    if (slot < 0) return false;
    if (slot == head_) {
        return acknowledgeCurrent();
    }
    for (int i = slot; i != head_; i = (i + 1) % CB_QUEUE_SIZE) {
        int next = (i + 1) % CB_QUEUE_SIZE;
        items_[i] = items_[next];
    }
    items_[head_] = BellItem();
    head_ = (head_ + 1) % CB_QUEUE_SIZE;
    --count_;
    return true;
}

int BellQueue::pendingCount() const { return count_; }
int BellQueue::capacity() const  { return CB_QUEUE_SIZE; }

const BellItem* BellQueue::current() const {
    if (count_ == 0) return nullptr;
    return &items_[head_];
}

const BellItem* BellQueue::itemAt(int i) const {
    if (i < 0 || i >= count_) return nullptr;
    return &items_[(head_ + i) % CB_QUEUE_SIZE];
}

uint32_t BellQueue::lastSeq() const { return nextSeq_ - 1; }

String BellQueue::queueJson() const {
    String out = "[";
    for (int i = 0; i < count_; ++i) {
        const BellItem* it = itemAt(i);
        if (!it) continue;
        if (i > 0) out += ",";
        out += "{\"seq\":";
        out += String(it->seq);
        out += ",\"source\":\"";
        out += it->source;
        out += "\",\"text\":\"";
        out += it->text;
        out += "\",\"age_ms\":";
        out += String(millis() - it->createdMs);
        out += "}";
    }
    out += "]";
    return out;
}

String BellQueue::queueStatusJson() const {
    String out = "\"pending\":" + String(count_) +
                 ",\"capacity\":" + String(CB_QUEUE_SIZE);
    const BellItem* it = current();
    if (it) {
        out += ",\"seq\":" + String(it->seq) +
               ",\"source\":\"" + it->source +
               "\",\"text\":\"" + it->text + "\"";
    } else {
        out += ",\"seq\":0,\"source\":\"\",\"text\":\"\"";
    }
    return out;
}
