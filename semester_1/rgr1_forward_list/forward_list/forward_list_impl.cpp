#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_->next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(head_);
}

ForwardList::ForwardList() : head_(new Node(0)), size_(0) {}

ForwardList::ForwardList(const ForwardList& other) : head_(new Node(0)), size_(0) {
    Node* tail = head_;
    for (Node* cur = other.head_->next_; cur != nullptr; cur = cur->next_) {
        Node* node = new Node(cur->value_);
        tail->next_ = node;
        tail = node;
        ++size_;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) : head_(new Node(0)), size_(0) {
    Node* tail = head_;
    for (size_t i = 0; i < count; ++i) {
        Node* node = new Node(value);
        tail->next_ = node;
        tail = node;
        ++size_;
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> list) : head_(new Node(0)), size_(0) {
    Node* tail = head_;
    for (int32_t value : list) {
        Node* node = new Node(value);
        tail->next_ = node;
        tail = node;
        ++size_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        ForwardList tmp(other);
        Node* tmp_head = head_;
        head_ = tmp.head_;
        tmp.head_ = tmp_head;

        size_t tmp_size = size_;
        size_ = tmp.size_;
        tmp.size_ = tmp_size;
    }
    return *this;
}

ForwardList::~ForwardList() {
    Clear();
    delete head_;
}

void ForwardList::PushFront(int32_t value) {
    Node* node = new Node(value);
    node->next_ = head_->next_;
    head_->next_ = node;
    ++size_;
}

void ForwardList::PopFront() {
    if (head_->next_ == nullptr) {
        return;
    }
    Node* old = head_->next_;
    head_->next_ = old->next_;
    delete old;
    --size_;
}

void ForwardList::Remove(int32_t value) {
    Node* prev = head_;
    Node* cur = head_->next_;
    while (cur != nullptr) {
        if (cur->value_ == value) {
            prev->next_ = cur->next_;
            delete cur;
            cur = prev->next_;
            --size_;
        } else {
            prev = cur;
            cur = cur->next_;
        }
    }
}

void ForwardList::Clear() {
    Node* cur = head_->next_;
    while (cur != nullptr) {
        Node* next = cur->next_;
        delete cur;
        cur = next;
    }
    head_->next_ = nullptr;
    size_ = 0;
}

bool ForwardList::FindByValue(int32_t value) {
    for (Node* cur = head_->next_; cur != nullptr; cur = cur->next_) {
        if (cur->value_ == value) {
            return true;
        }
    }
    return false;
}

void ForwardList::Print(std::ostream& os) {
    for (Node* cur = head_->next_; cur != nullptr; cur = cur->next_) {
        os << cur->value_;
        if (cur->next_ != nullptr) {
            os << ' ';
        }
    }
}

int32_t ForwardList::Front() const {
    if (head_->next_ == nullptr) {
        return 0;
    }
    return head_->next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (&other == this || other.head_->next_ == nullptr) {
        return;
    }

    Node* pos_node = pos.position_;
    if (pos_node == nullptr) {
        return;
    }

    Node* first = other.head_->next_;
    Node* last = first;
    while (last->next_ != nullptr) {
        last = last->next_;
    }

    last->next_ = pos_node->next_;
    pos_node->next_ = first;

    size_ += other.size_;
    other.head_->next_ = nullptr;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* pos_node = pos.position_;
    Node* it_node = it.position_;
    if (pos_node == nullptr || it_node == nullptr) {
        return;
    }

    Node* moved = it_node->next_;
    if (moved == nullptr) {
        return;
    }

    if (&other == this) {
        if (pos_node == it_node || pos_node == moved) {
            return;
        }
        it_node->next_ = moved->next_;
        moved->next_ = pos_node->next_;
        pos_node->next_ = moved;
        return;
    }

    it_node->next_ = moved->next_;
    --other.size_;

    moved->next_ = pos_node->next_;
    pos_node->next_ = moved;
    ++size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
                              ConstIterator last) {
    Node* pos_node = pos.position_;
    Node* first_node = first.position_;
    Node* last_node = last.position_;
    if (pos_node == nullptr || first_node == nullptr || first_node == last_node) {
        return;
    }

    Node* range_first = first_node->next_;
    if (range_first == nullptr) {
        return;
    }

    Node* range_last = nullptr;
    Node* cur = range_first;
    size_t count = 0;
    while (cur != nullptr && cur != last_node) {
        range_last = cur;
        ++count;
        cur = cur->next_;
    }
    if (count == 0) {
        return;
    }
    Node* after_range = cur;

    if (&other == this) {
        for (Node* node = range_first; node != after_range; node = node->next_) {
            if (node == pos_node) {
                return;
            }
        }

        first_node->next_ = after_range;
        range_last->next_ = pos_node->next_;
        pos_node->next_ = range_first;
        return;
    }

    first_node->next_ = after_range;
    other.size_ -= count;

    range_last->next_ = pos_node->next_;
    pos_node->next_ = range_first;
    size_ += count;
}
