#include <iostream>
#include <string>
#include"endpoint.h"
using namespace std;
using namespace boost;
#include"asio_server.h"
#include"Server.h"
#include"AsioIOServicePool.h"
int main()
{
	try{
		std::cout << "Starting server on port 3333..." << std::endl;
		auto pool = AsioIOServicePool::GetInstance();
		asio::io_context ios;
		//服务器优雅退出
		boost::asio::signal_set signals(ios, SIGINT, SIGTERM);
		signals.async_wait([&ios,pool](auto, auto) {
			ios.stop();
			pool->Stop();
			});
	    Server server(ios, 3333);  // 创建Server对象并保持存活
		std::cout << "Server started, waiting for connections..." << std::endl;
	    ios.run();
		
	//accept_new_connection();
     }
	catch (const boost::system::system_error& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		// 这里可以根据异常信息进行相应的错误处理，比如重新尝试、提示用户等
	}
	return 0;
}