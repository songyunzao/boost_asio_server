#include "Server.h"
Server::Server(asio::io_context& _ios, int port) :ios(_ios), acceptor(_ios, asio::ip::tcp::endpoint(asio::ip::address_v4::any(), port)) {
	std::cout << "Server: binding to port " << port << std::endl;
	acceptor.listen();
	std::cout << "Server: listening for connections..." << std::endl;
	start_accept();
}
void Server::start_accept() {
	auto& IOS = AsioIOServicePool::GetInstance()->GetIOService();
	std::shared_ptr<Session>new_session = std::make_shared<Session>(IOS, this);
	acceptor.async_accept(new_session->getsock(), std::bind(&Server::handle_accept, this, new_session, std::placeholders::_1));
}

void Server::handle_accept(std::shared_ptr<Session>new_session, const system::error_code& error) {
	if (!error) {
		std::cout << "Client connected successfully!" << std::endl;
		new_session->start();
		//加锁，保护线程安全
		lock_guard<mutex> lock(_mutex);
		sess_map.insert(std::make_pair(new_session->getuuid(), new_session));
		start_accept();
	}
	else {
		//delete new_session;
		if (error == asio::error::operation_aborted) {
			std::cout << "Server shutting down..." << std::endl;
		} else {
			std::cerr << "Accept error: " << error.message() << std::endl;
			start_accept();
		}
	}
}

void Server::ClearSession(std::string uuid) {
	sess_map.erase(uuid);
}