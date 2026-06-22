#pragma once

/**
 * A simple counter class.
 * Tracks an integer value that can be incremented or reset.
 */
class Counter {
public:
    /**
     * Increments the counter by a given amount.
     * @param amount How much to add.
     * @return The new counter value.
     */
    int increment(int amount);

    /**
     * Resets the counter to zero.
     */
    void reset();

    /** The current count. */
    int count;
};
