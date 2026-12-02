#include <array>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace sem10 {

class Stack {
    std::vector<int> data;

   public:
    bool empty() const {
        return data.empty();
    }

    void push(int value) {
        data.push_back(value);
    }

    int pop() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        const int value = data.back();
        data.pop_back();
        return value;
    }

    void print() const {
        std::cout << "bottom [ ";
        for (int value : data) {
            std::cout << value << ' ';
        }
        std::cout << "] top\n";
    }
};

// Transfers all elements into a new stack. The input becomes
// empty.
Stack reverse_stack(Stack& input) {
    Stack output;
    std::cout << "Before transfer:\ninput: ";
    input.print();
    std::cout << "output: ";
    output.print();
    while (!input.empty()) {
        const int value = input.pop();
        std::cout << "input.pop() -> " << value << "\ninput: ";
        input.print();
        std::cout << "output: ";
        output.print();
        output.push(value);
        std::cout << "output.push(" << value << ")\ninput: ";
        input.print();
        std::cout << "output: ";
        output.print();
    }
    return output;
}

struct Item {
    int value;
    int priority;
};

class PriorityQueue {
    std::vector<Item> data;

   public:
    bool empty() const {
        return data.empty();
    }

    void enqueue(int value, int priority) {
        data.push_back({value, priority});
    }

    Item dequeue() {
        if (empty()) {
            throw std::underflow_error(
                "Priority queue is empty");
        }
        std::size_t best = 0;
        for (std::size_t i = 1; i < data.size(); ++i) {
            // Strict comparison preserves arrival order for
            // equal priorities.
            if (data[i].priority > data[best].priority) {
                best = i;
            }
        }
        const Item result = data[best];
        data.erase(
            data.begin() +
            static_cast<std::vector<Item>::difference_type>(
                best));
        return result;
    }

    void print() const {
        std::cout << "array: [ ";
        for (const Item& item : data)
            std::cout << '(' << item.value
                      << ",p=" << item.priority << ") ";
        std::cout << "] size=" << data.size() << '\n';
    }
};

class Deque {
    static constexpr int capacity = 6;
    std::array<int, capacity> data{};
    int head = 0;
    int size = 0;

    int position(int offset) const {
        return (head + offset) % capacity;
    }

    void check_space() const {
        if (size == capacity) {
            throw std::overflow_error("Deque is full");
        }
    }

    void check_nonempty() const {
        if (size == 0) {
            throw std::underflow_error("Deque is empty");
        }
    }

   public:
    void push_front(int value) {
        check_space();
        head = position(capacity - 1);
        data[head] = value;
        ++size;
    }

    void push_back(int value) {
        check_space();
        data[position(size)] = value;
        ++size;
    }

    int pop_front() {
        check_nonempty();
        const int value = data[head];
        head = position(1);
        --size;
        return value;
    }

    int pop_back() {
        check_nonempty();
        --size;
        return data[position(size)];
    }

    void print() const {
        std::cout << "indexes:  0 1 2 3 4 5\narray:   [ ";
        for (int i = 0; i < capacity; ++i) {
            const int offset = (i - head + capacity) % capacity;
            if (offset < size)
                std::cout << data[i] << ' ';
            else
                std::cout << "- ";
        }
        std::cout << "] head=" << head << " size=" << size
                  << '\n';
        std::cout << "front [ ";
        for (int offset = 0; offset < size; ++offset) {
            std::cout << data[position(offset)] << ' ';
        }
        std::cout << "] back\n";
    }
};

void task1() {
    Stack input;
    input.print();
    for (int value : {4, 1, 3, 8}) {
        input.push(value);
        std::cout << "input.push(" << value << ")\n";
        input.print();
    }
    std::cout << "Input: ";
    input.print();
    Stack output = reverse_stack(input);
    std::cout << "Reversed: ";
    output.print();
    std::cout << "Input after transfer: ";
    input.print();
}

void task2() {
    PriorityQueue queue;
    queue.print();
    for (const Item& item :
         {Item{40, 1}, Item{10, 3}, Item{30, 2}, Item{80, 3}}) {
        queue.enqueue(item.value, item.priority);
        std::cout << "enqueue(" << item.value << ", "
                  << item.priority << ")\n";
        queue.print();
    }
    while (!queue.empty()) {
        const Item item = queue.dequeue();
        std::cout << "value=" << item.value
                  << ", priority=" << item.priority << '\n';
        queue.print();
    }
}

void task3() {
    Deque deque;
    deque.print();
    deque.push_back(4);
    std::cout << "push_back(4)\n";
    deque.print();
    deque.push_front(9);
    std::cout << "push_front(9)\n";
    deque.print();
    deque.push_back(8);
    std::cout << "push_back(8)\n";
    deque.print();
    std::cout << "pop_back -> " << deque.pop_back() << '\n';
    deque.print();
    std::cout << "pop_front -> " << deque.pop_front() << '\n';
    deque.print();
    std::cout << "pop_front -> " << deque.pop_front() << '\n';
    deque.print();
}

}  // namespace sem10

int main(int argc, char* argv[]) {
    const std::string_view choice = argc == 2 ? argv[1] : "";
    if (choice.size() != 1 || choice[0] < '1' ||
        choice[0] > '3') {
        std::cerr << "Usage: ./build/sem10 <1-3>\n";
        return 1;
    }
    constexpr std::array tasks{sem10::task1, sem10::task2,
                               sem10::task3};
    try {
        tasks[choice[0] - '1']();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
