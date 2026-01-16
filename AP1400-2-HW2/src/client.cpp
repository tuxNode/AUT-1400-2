#include "../include/client.h"
#include "../include/crypto.h"
#include "../include/server.h"

#include <cstddef>
#include <cstdint>
#include <random>
#include <string>

Client::Client(std::string id, const Server &server) : id(id), server(&server) {
  crypto::generate_key(publiuc_key, private_key);
}

std::string Client::get_id() const { return id; }

std::string Client::get_publickey() const { return publiuc_key; }

double Client::get_wallet() const { return server->get_wallet(id); }

// 对内容进行签名
std::string Client::sign(std::string txt) const {
  return crypto::signMessage(private_key, txt);
}

// 进行交易
bool Client::transfer_money(std::string receiver, double value) const {
  std::string trx = (id + "-" + receiver + "-" + std::to_string(value));
  return server->add_pending_trx(trx, sign(trx));
}

// 生成随机数
size_t Client::generate_nonce() {
  std::mt19937 gen(std::random_device{} ());
  std::uniform_int_distribution<size_t> dis(0, SIZE_MAX);
  return dis(gen);
}