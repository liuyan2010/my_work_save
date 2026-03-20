/*
 * Copyright (c) 2019 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

#include <stdint.h>
#include <cstring>
#include <vector>

template <typename T>
class CircularBuffer {
   public:
    CircularBuffer(size_t max_count) : max_count_(max_count), buffer_(max_count) {}

    // Resets the circular buffer.
    void Clear() {
        head_ = 0;
        tail_ = 0;
        count_ = 0;
    }

    // Pushes items into the buffer. Returns false if an overrun occurs.
    bool Push(const T* items, size_t item_count) {
        // Are we blowing away all of the content?
        if (item_count >= max_count_) {
            ::std::memcpy(buffer_.data(), &items[item_count - max_count_], max_count_ * sizeof(T));
            count_ = max_count_;
            head_ = 0;
            tail_ = 0;
            return false;
        }

        ssize_t overrun = count_ + item_count - max_count_;

        // Do we need to split the copy?
        if (head_ + item_count >= max_count_) {
            auto count = max_count_ - head_;
            ::std::memcpy(&buffer_[head_], items, count * sizeof(T));
            item_count -= count;
            items += count;
            head_ = 0;
        }

        if (item_count) {
            ::std::memcpy(&buffer_[head_], items, item_count * sizeof(T));
            head_ += item_count;
        }

        if (overrun > 0) {
            tail_ = head_;
            count_ = max_count_;
            return false;
        }

        count_ = overrun + max_count_;
        return true;
    }

    // Pops up to the requested word count from the buffer.
    // Returns the number of items poped.
    size_t Pop(T* items, size_t item_count) {
        if (item_count > count_) {
            item_count = count_;
        }
        if (!item_count) return 0;

        auto result = item_count;

        if (tail_ + item_count >= max_count_) {
            auto count = max_count_ - tail_;
            ::std::memcpy(items, &buffer_[tail_], count * sizeof(T));
            item_count -= count;
            items += count;
            tail_ = 0;
            count_ -= count;
        }

        if (item_count) {
            ::std::memcpy(items, &buffer_[tail_], item_count * sizeof(T));
            tail_ += item_count;
            count_ -= item_count;
        }

        return result;
    }

    size_t size() const { return count_; }
    size_t max_size() const { return max_count_; }

    const size_t max_count_;
    size_t head_ = 0;
    size_t tail_ = 0;
    size_t count_ = 0;
    ::std::vector<T> buffer_;
};

#endif  // CIRCULAR_BUFFER_H
