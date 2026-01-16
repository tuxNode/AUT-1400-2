#ifndef BST_H
#define BST_H

#include <functional>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <ostream>
/*
 * 采用dummy node 来简化设计逻辑
 * 真正的root node 在dummy node -> left 上
 * */
class BST {
public:
  class Node;

private:
  Node *root;

  bool delete_impl(Node *&node, int value);

public:
  size_t count = 0;
  BST(std::initializer_list<int> list); // 支持花括号直接初始化
  BST(const BST &other);
  BST &operator=(const BST &other);
  BST(BST &&other) noexcept;            // 移动构造函数
  BST &operator=(BST &&other) noexcept; // 移动赋值函数

  ~BST();

  Node *&get_root();
  Node *get_root() const;
  void bfs(std::function<void(Node *&node)>
               func); // 层序遍历，对每个遍历到的节点执行传入的函数操作
  size_t length();
  bool add_node(int value);
  Node **find_node(int value);
  Node **find_parrent(int value);
  Node **find_successor(int value);
  bool delete_node(int value);
};

class BST::Node {
public:
  int value;
  Node *left;
  Node *right;

  Node(int value, Node *left, Node *right);
  Node();
  Node(const Node &other);
};

bool operator>(const BST::Node &other, int value);
bool operator>=(const BST::Node &other, int value);
bool operator<(const BST::Node &other, int value);
bool operator<=(const BST::Node &other, int value);
bool operator==(const BST::Node &other, int value);

bool operator>(int value, const BST::Node &other);
bool operator>=(int value, const BST::Node &other);
bool operator<(int value, const BST::Node &other);
bool operator<=(int value, const BST::Node &other);
bool operator==(int value, const BST::Node &other);

std::ostream &operator<<(std::ostream &os, const BST::Node &node);
std::ostream &operator<<(std::ostream &os, const BST &bst);
BST &operator++(BST &bst);
BST operator++(BST &bst, int);

#endif // BST_H
