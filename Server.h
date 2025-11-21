#pragma once
#include"Session.h"
#include<memory>
#include<map>
#include<boost/asio.hpp>
#include<boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include<string>
#include"AsioIOServicePool.h"
using namespace boost;
class Server
{
public:
	Server(asio::io_context& _ios, int port);
	void ClearSession(std::string);
private:
	asio::io_context& ios;
	asio::ip::tcp::acceptor acceptor;
	void start_accept();
	void handle_accept(std::shared_ptr<Session> new_session, const boost::system::error_code& error);
	std::map<std::string, std::shared_ptr<Session>>sess_map;
	std::mutex _mutex;
};

