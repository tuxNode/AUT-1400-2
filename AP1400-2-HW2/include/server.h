#ifndef SERVER_H
#define SERVER_H

#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "../include/client.h"
// 采用向前声明，防止展开include时候发生循环依赖
class Client;

extern std::vector<std::string> pending_trxs;
class Server {
public:
  Server();
  std::shared_ptr<Client> add_client(std::string id);
  std::shared_ptr<Client> get_client(std::string id) const;
  double get_wallet(std::string id) const;

  // 工具类函数直接使用static不依赖对象的创建
  static bool parse_trx(std::string trx, std::string& sender, std::string& receiver,
                 double& value);

  bool add_pending_trx(std::string trx, std::string signature) const;
  std::size_t mine();

private:
  std::map<std::shared_ptr<Client>, double> clients;
};

void show_wallets(const Server& server);
#endif // SERVER_H
