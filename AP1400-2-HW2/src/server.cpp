#include "../include/server.h"
#include "../include/crypto.h"

#include <cstddef>
#include <map>
#include <memory>
#include <openssl/asn1.h>
#include <openssl/bn.h>
#include <random>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

// 保存待确认交易 
std::vector<std::string> pending_trxs;

Server::Server() { clients = {}; }

std::string randomInt() {
    std::mt19937 gen(std::random_device{} ());
    std::uniform_int_distribution<> dis(0, 9);
    return std::to_string(dis(gen));
}

// 添加用户
std::shared_ptr<Client> Server::add_client(std::string id) {
    for (auto& c : clients) {
        if (c.first->get_id() == id) {
            id += randomInt() + randomInt();
            break;
        }
    }
    std::shared_ptr<Client> cli = std::make_shared<Client>(id, *this);
    clients[cli] = 5;
    return cli;
}

std::shared_ptr<Client> Server::get_client(std::string id) const {
    for (auto [client_ptr, coins] : clients) {
        if (client_ptr->get_id() == id) {
            return client_ptr;
        }
    }
    return nullptr;
}

double Server::get_wallet(std::string id) const {
    for (auto [client_ptr, coins] : clients) {
        if (client_ptr->get_id() == id) {
            return coins;
        }
    }
    return 0;
}

// 检查交易信息字符串
bool Server::parse_trx(std::string trx, std::string& sender, std::string& receiver, double& value) {
    // 正则表达式实现字符串匹配
    std::regex pattern( "(\\w+)-(\\w+)-(\\d+\\.\\d+)");

    std::smatch match;
    // 检测交易记录字符串是否合法
    if (std::regex_match(trx, match, pattern)) {
        sender = match[1];
        receiver = match[2];
        value = std::stod(match[3]);
        return true;
    } else throw std::runtime_error("trx doesn't match format");
        
    return false;
}

// 验证发送者签名,并检查是否有足够资金进行交易
//! note signature是签名后的数据
bool Server::add_pending_trx(std::string trx, std::string signature) const {
    std::string sender, receiver;
    double coins;
    parse_trx(trx, sender, receiver, coins);
    // 获取用户指针
    auto sender_ptr = get_client(sender);
    auto receive_ptr = get_client(receiver);

    // 空判断
    if (!sender_ptr || !receive_ptr) return false;

    // 返回验证签名的结果
    bool authentic = crypto::verifySignature(sender_ptr->get_publickey(), trx, signature);

    // 将已经确认但没有生效的交易放入内存池中
    if (authentic && clients.at(sender_ptr) >= coins) {
        pending_trxs.push_back(trx);
        return true;
    }
    return false;
}

// 矿工打包交易成为区块
// 返回nonce便于验证是否挖开区块
size_t Server::mine() {
    std::string mempool {}; // 定义内存池
    for (std::string trx : pending_trxs) { // 把所有交易当成一个字符串
        mempool += trx;
    }
    bool successful = false;
    size_t nonce = 0;

    while (!successful) {
        // 遍历，模拟所有矿工在竞争记账权的情况，谁先计算出来，谁就可以记账
        for (auto& [client_ptr, coins] : clients) {
            nonce = client_ptr->generate_nonce(); // 将nonce定义为随机数
            std::string final_string = mempool + std::to_string(nonce);
            std::string hash {crypto::sha256(final_string)}; 

            // 检查字符串前10是否有000,定义挖矿成功条件
            // find找不到会返回std::string::npos
            if (hash.substr(0, 10).find("000") != std::string::npos) { 
                clients[client_ptr] += 6.25; // 奖励挖矿者
                successful = true;
                // 让交易真正发生（记账), 将pending_trxs中的所有交易真正发生
                for (auto& trx : pending_trxs) {
                    std::string sender, receiver;
                    double coins;
                    parse_trx(trx, sender, receiver, coins);
                    clients[get_client(sender)] -= coins;
                    clients[get_client(receiver)] += coins;
                }
                pending_trxs.clear();
                return nonce;
            }
        }
    }
    return nonce;
}

void show_wallets(const Server& server) {
	std::cout << std::string(20, '*') << std::endl;
    /*
        * a hack way to visit the private member varible of server
        * constrained by the rule, which doesn't allow us to modify `class Server`
    */
	for (const auto& client : *((std::map<std::shared_ptr<Client>, double>*)&server)) 
		std::cout << client.first->get_id() << " : " << client.second << std::endl;
	std::cout << std::string(20, '*') << std::endl;
}