#ifndef CS19_DNA_SEQUENCE_H_
#define CS19_DNA_SEQUENCE_H_

#include <memory>
#include <string>

namespace cs19 {
class DnaSequence {
 private:
  struct Node {
    char letter;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;
    Node(char input) : letter(input) {}
  };
  std::shared_ptr<Node> head;
  std::shared_ptr<Node> tail;

 public:
  std::size_t size_ = 0;
  //  Construct empty sequence
  DnaSequence();

  // std::string Constructor

  DnaSequence(const std::string &sequence);

  // bool op
  bool operator==(const DnaSequence &another);

  // refernce op
  char &operator[](std::size_t pos);

  // push_back()
  void push_back(char val);
  // size()
  std::size_t size();

  void remove_all(const DnaSequence &motif);

  void splice_after(DnaSequence &that);

  void splice_before(DnaSequence &that);
};  // class
}  // namespace cs19

#endif
