#pragma once
#include"MsgNode.h"
#include<boost/asio.hpp>
#include<boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include<memory>
#include<string>
#include<queue>
using namespace boost;
#define MAX_LENGTH  1024*2
#define HEAD_LENGTH 2
#define HEAD_TOTAL_LEN 4
#define HEAD_DATA_LEN 2
#define MAX_SENDQUE 1000
// 前向声明，避免循环包含
class Server;
class LogicSystem;
class Session:public std::enable_shared_from_this<Session>
{
	friend class LogicSystem;
public:
	Session(asio::io_context& ios, Server* ser) :sock(ios), server(ser), _b_head_parse(false) {
		boost::uuids::uuid  a_uuid = boost::uuids::random_generator()();
		uuid = boost::uuids::to_string(a_uuid);
		_recv_head_node = std::make_shared<MsgNode>(HEAD_TOTAL_LEN);
		// _recv_msg_node 将在需要时动态创建，初始为nullptr
	}
	asio::ip::tcp::socket& getsock() {
		return sock;
	}
	std::string getuuid();
	void start();
private:
	void handle_read(const boost::system::error_code& error, size_t bytes_transfered, std::shared_ptr<Session> self_shared);
	void handle_write(const boost::system::error_code& error, std::shared_ptr<Session> self_shared);
	asio::ip::tcp::socket sock;
	char _data[MAX_LENGTH];
	Server* server;
	std::string uuid;
	void Send(std::string msg, short msgid);
	void Send(char* msg, short max_length, short msgid);
	std::queue<std::shared_ptr<SendNode>>send_que;
	std::mutex _send_lock;
	std::shared_ptr<RecvNode> _recv_msg_node;//_recv_msg_node用来存储接受的消息体信息
	bool _b_head_parse;//_b_head_parse表示是否处理完头部信息
	std::shared_ptr<MsgNode> _recv_head_node;//_recv_head_node用来存储接受的消息头信息
};
class LogicNode {
	friend class LogicSystem;
public:
	LogicNode(std::shared_ptr<Session>, std::shared_ptr<RecvNode>);
	std::shared_ptr<Session> _session;
	std::shared_ptr<RecvNode> _recvnode;
};

