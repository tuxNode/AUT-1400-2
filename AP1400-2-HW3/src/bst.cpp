#include "../include/bst.h"

#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <queue>
#include <vector>

BST::BST(std::initializer_list<int> list) {
  root = new BST::Node(0, nullptr, nullptr);

  // 遍历花括号中的内容,并添加节点
  for (auto i : list) {
    add_node(i);
  }
}

// 工具函数
static void copy_bst(BST::Node *src, BST::Node *&dst) {
  if (!src) {
    dst = nullptr;
    return;
  }

  dst = new BST::Node(src->value, nullptr, nullptr);
  copy_bst(src->left, dst->left);
  copy_bst(src->right, dst->right);
}

// 拷贝构造函数
BST::BST(const BST &other) {
  root = new Node(0, nullptr, nullptr); // dummy

  if (other.root->left) {
    copy_bst(other.root->left, root->left);
    count = other.count;
  }
}

// 拷贝赋值函数
BST &BST::operator=(const BST &other) {
  if (this == &other)
    return *this;
  this->~BST();
  root = new Node(other.root->value, nullptr, nullptr);
  count = other.count;
  copy_bst(other.root, this->root);
  return *this;
}

BST::BST(BST &&other) noexcept {
  root = other.root;
  other.root = new Node(0, nullptr, nullptr);
  count = other.count;
}

BST &BST::operator=(BST &&bst) noexcept {
  if (this != &bst) {
    this->~BST();
    this->root = new Node(bst.root->value, 0, 0);
    this->root->left = bst.root->left;
    count = bst.count;
    bst.root->left = nullptr;
  }
  return *this;
}

// 通过dummy node 取出真正的root node
BST::Node *&BST::get_root() { return root->left; }
BST::Node *BST::get_root() const { return root->left; }

void BST::bfs(std::function<void(Node *&node)> func) {
  if (get_root() == nullptr)
    return;
  // 定义一个队列来遍历
  std::queue<Node *> que;
  que.push(get_root());
  // 最终目的是遍历全部节点
  while (!que.empty()) {
    auto node = que.front();
    que.pop();
    func(node);
    if (node->left) {
      que.push(node->left);
    }
    if (node->right) {
      que.push(node->right);
    }
  }
}

// 计算节点数量,除去dummy node
// 这里采用dummy node的value存储节点总数
size_t BST::length() { return count; }
// size_t BST::length() {
//   size_t cnt = 0;
//   bfs([&](Node *&node) -> void { ++cnt; });
//   return cnt;
// }

bool BST::add_node(int value) {
  // 无根节点的情况，则添加一个根节点
  if (get_root() == nullptr) {
    root->left = new Node(value, nullptr, nullptr);
    // ++root->value; // 用dummy node 的value来存储整个二叉树节点数量
    ++count;
    return true;
  }

  Node *ptr = get_root();
  Node *parrent{};
  // 寻找插入位置
  while (ptr) {
    parrent = ptr; // 记录父节点,每次都会更新
    if (value < ptr->value) {
      ptr = ptr->left; // 直到ptr为null的时候退出循环
    } else if (value > ptr->value) {
      ptr = ptr->right;
    } else {
      return false;
    }
  }

  // 真正写入节点
  if (value < parrent->value) {
    parrent->left = new Node(value, nullptr, nullptr);
  } else if (value > parrent->value) {
    parrent->right = new Node(value, nullptr, nullptr);
  } else
    return false;

  ++count;
  return true;
}

// 二级指针不仅可以查找目标节点的地址,还可以操作其父节点
BST::Node **BST::find_node(int value) {
  Node *root = get_root();
  // 检查根指针是否为空
  if (root == nullptr)
    return nullptr;

  Node *parrent = root; // 记录父节点
  while (root) {
    if (root->value == value)
      break;
    else if (value > root->value) {
      parrent = root;
      root = root->right;
    } else if (value < root->value) {
      parrent = root;
      root = root->left;
    } else
      return nullptr;
  }

  if (root) {
    if (parrent->left && parrent->left->value == value)
      return &(parrent->left); // 对parrent对象中的left指针进行取地址
    if (parrent->right && parrent->right->value == value)
      return &(parrent->right);
  }
  // 所以实际上返回的一个指针指向parrent中指向left指针的地址
  return nullptr;
}

// 直接采用双指针的设计
BST::Node **BST::find_parrent(int value) {
  Node **root = &(get_root());
  Node **parrent{};

  while (*root) {
    if ((*root)->value == value)
      break;

    parrent = root;
    if ((*root)->value > value) {
      root = &((*root)->left);
    } else if ((*root)->value < value) {
      root = &((*root)->right);
    } else
      break;
  }
  return parrent;
}

// 中序遍历工具函数
static void inorder_traversal(BST::Node *root, std::vector<BST::Node *> &res) {
  if (root) {
    inorder_traversal(root->right, res);
    res.push_back(root);
    inorder_traversal(root->left, res);
  }
}

// 返回中序遍历的后继节点 面向测试编程:)
BST::Node **BST::find_successor(int value) {
  Node *root = get_root();
  if (root == nullptr)
    return nullptr;

  std::vector<Node *> res;
  inorder_traversal(root, res);

  int i = 0;
  for (; i < res.size(); ++i) {
    if (res[i]->value == value)
      break;
  }
  return i + 1 < res.size() ? find_node(res[i + 1]->value) : nullptr;
}

// bool BST::delete_node(int value) {
//   Node *root = get_root();
//   if (root == nullptr)
//     return false;
//
//   Node **pnode = find_node(value); // 定位节点
//   if (pnode == nullptr)
//     return false;
//   Node *node = *pnode; // 取出父节点
//
//   if (node->left == nullptr && node->right == nullptr) {
//     pnode = nullptr;
//     delete node;
//     --count;
//     return true;
//   }
//
//   if (node->left == nullptr) {
//     *pnode = node->right; // 修改父节点存储的指针
//     delete node;
//     node = nullptr;
//   } else if (node->right == nullptr) {
//     *pnode = node->left;
//     delete node;
//     node = nullptr;
//   } else {
//     Node *max = find_max(node->left); // 寻找左子树最大的
//     Node **pmax = find_parrent(max->value);
//     std::swap(max->value, node->value);
//     (*pmax)->right = nullptr;
//     delete max;
//   }
//   --count;
//   return true;
// }

bool BST::delete_node(int value) { return delete_impl(get_root(), value); }

bool BST::delete_impl(Node *&node, int value) {
  if (!node)
    return false;

  if (value < node->value)
    delete_impl(node->left, value);
  if (value > node->value)
    delete_impl(node->right, value);

  // 无左右子树
  if (!node->left && node->right) {
    delete node;
    node = nullptr; // 父节点
  }
  // 只有左子树
  if (!node->right && node->left) {
    Node *tmp = node;
    node = node->left;
    delete node;
  }
  // 只有右子树
  if (!node->left && node->right) {
    Node *tmp = node;
    node = node->right;
    delete tmp;
  }
  // 有两个子树
  if (node->left && node->right) {
    Node *max = node->right;
    while (max->left) {
      max = max->left;
    }
    node->value = max->value;
    delete_impl(node->right, value);
  }
  --count;
  return true;
}

BST::~BST() {
  std::vector<Node *> nodes;
  bfs([&](BST::Node *&node) { nodes.push_back(node); });
  for (auto &p : nodes) {
    delete p;
  }
  delete root;
}

BST::Node::Node(int value, Node *left, Node *right)
    : value(value), left(left), right(right) {}

BST::Node::Node() : value(0), left(nullptr), right(nullptr) {}

// 拷贝构造函数
BST::Node::Node(const Node &other)
    : Node(other.value, other.left, other.right) {}

bool operator>(const BST::Node &other, int value) {
  return other.value > value;
}

bool operator>=(const BST::Node &other, int value) {
  return other.value >= value;
}

bool operator<(const BST::Node &other, int value) {
  return other.value < value;
}

bool operator<=(const BST::Node &other, int value) {
  return other.value <= value;
}

bool operator==(const BST::Node &other, int value) {
  return other.value == value;
}

bool operator>(int value, const BST::Node &other) {
  return value > other.value;
}

bool operator>=(int value, const BST::Node &other) {
  return value >= other.value;
}

bool operator<(int value, const BST::Node &other) {
  return value < other.value;
}

bool operator<=(int value, const BST::Node &other) {
  return value <= other.value;
}

bool operator==(int value, const BST::Node &other) {
  return value == other.value;
}

std::ostream &operator<<(std::ostream &os, const BST::Node &node) {
  os << std::hex << &os << std::dec << "\t=> value:" << node.value
     << "\tleft:" << std::left << std::setw(20) << std::hex << node.left
     << "\tright:" << node.right << std::dec;
  return os;
}
std::ostream &operator<<(std::ostream &os, const BST &bst) {
  std::cout << std::string(82, '*') << std::endl;
  std::queue<BST::Node *> q;
  q.push(bst.get_root());
  while (!q.empty()) {
    auto node = q.front();
    q.pop();
    std::cout << *node << std::endl;
    if (node->left)
      q.push(node->left);
    if (node->right)
      q.push(node->right);
  }
  std::cout << std::string(82, '*') << std::endl;
  return os;
}

BST &operator++(BST &bst) {
  bst.bfs([](BST::Node *&node) { ++node->value; });
  return bst;
}

BST operator++(BST &bst, int) {
  BST b(bst);
  ++bst;
  return b;
}
