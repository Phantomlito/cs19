#include "cs19dna_sequence.h"

#include <memory>
#include <string>

namespace cs19 {
// default constructor
DnaSequence::DnaSequence() : head(nullptr), tail(nullptr), size_(0) {}

// std::string Constructor

DnaSequence::DnaSequence(const std::string &sequence) {
  for (char c : sequence) {
    std::shared_ptr<Node> working_node = std::make_shared<Node>(c);

    if (!head) {
      head = working_node;
      tail = working_node;
    } else {
      working_node->prev = tail;
      tail->next = working_node;
      tail = working_node;
    }
    ++size_;
  }
}

bool DnaSequence::operator==(const DnaSequence &another) {
  if (this->head == nullptr && another.head == nullptr) {
    return true;
  } else {
    std::shared_ptr<cs19::DnaSequence::Node> working_node_1 = this->head;
    std::shared_ptr<cs19::DnaSequence::Node> working_node_2 = another.head;

    while (working_node_1 != nullptr && working_node_2 != nullptr) {
      if (working_node_1->letter != working_node_2->letter) {
        return false;
      }
      working_node_1 = working_node_1->next;
      working_node_2 = working_node_2->next;
    }
    return (working_node_1 == nullptr && working_node_2 == nullptr);
  }
}  // bool op == overload
char &DnaSequence::operator[](std::size_t pos) {
  std::shared_ptr<Node> working_node = this->head;
  if (working_node == nullptr) {
    throw "empty link";
  }

  std::size_t idx = 0;

  while (working_node != nullptr && idx < pos) {
    working_node = working_node->next;
    idx++;
  }

  return working_node->letter;
}  // char& opperator[]

void DnaSequence::push_back(char val) {
  std::shared_ptr new_node = std::make_shared<Node>(val);

  if (!head) {
    head = new_node;
    tail = new_node;
  } else {
    new_node->prev = tail;
    tail->next = new_node;
    tail = new_node;
  }
  ++size_;
}  // push_back void

std::size_t DnaSequence::size() { return this->size_; }

void DnaSequence::remove_all(const DnaSequence &motif) {
  std::shared_ptr<Node> working_node = this->head;
  std::shared_ptr<Node> working_motif_node = motif.head;

  if (working_node == nullptr || working_motif_node == nullptr) {
    return;
  }

  // traversing list
  while (working_node) {
    // screen shot node we're at in list and motif head
    std::shared_ptr<Node> temp_node = working_node;
    std::shared_ptr<Node> temp_motif = motif.head;

    size_t size_decremenation = 0;
    // while we're not at end of either list and the letter match
    while (temp_node && temp_motif && temp_node->letter == temp_motif->letter) {
      temp_node = temp_node->next;
      temp_motif = temp_motif->next;
      size_decremenation++;
    }
    if (!temp_motif) {
      size_ -= size_decremenation;
      std::shared_ptr<Node> previous = working_node->prev.lock();
      std::shared_ptr<Node> next = temp_node;

      if (working_node == this->head) {
        this->head = next;
      }
      if (previous) {
        previous->next = next;
      }
      if (next) {
        next->prev = previous;
      }
      working_node = next;
    } else {
      working_node = working_node->next;
    }
  }
}  // remove all

// splices
void DnaSequence::splice_after(DnaSequence &that) {
  if (that.head == nullptr || this->head == nullptr) {
    return;
  } else {
    this->tail->next = that.head;
    that.head->prev = this->tail;
    this->tail = that.tail;

    this->size_ += that.size_;
  }
  that.size_ = 0;
  that.head = nullptr;
  that.tail = nullptr;
}  // splice after

void DnaSequence::splice_before(DnaSequence &that) {
  if (that.head == nullptr || this->head == nullptr) {
    return;
  } else {
    that.tail->next = this->head;
    this->head->prev = that.tail;
    this->head = that.head;

    this->size_ += that.size_;
  }
  that.size_ = 0;
  that.head = nullptr;
  that.tail = nullptr;
}  // splice before

}  // namespace cs19
