#include "AsioIOServicePool.h"
AsioIOServicePool::AsioIOServicePool(std::size_t size ):_ioServices(size),
_works(size), _nextIOService(0) {
	for (std::size_t i = 0;i < size;i++) {
		_works[i] = WorkPtr(new Work(_ioServices[i]));
	}
	for (std::size_t i = 0;i < size;i++) {
		_threads.emplace_back([this, i] {
			_ioServices[i].run();
			});
	}
}
boost::asio::io_context& AsioIOServicePool::GetIOService() {
	auto& ios = _ioServices[_nextIOService++];
	if (_nextIOService ==_ioServices.size()) {
		_nextIOService = 0;
	}

	return ios;
}
void AsioIOServicePool::Stop() {
	for (auto& work: _works) {
		work.reset();
	}
	for (auto& t : _threads) {
		t.join();
	}
}
AsioIOServicePool::~AsioIOServicePool() {
	std::cout << "AsioIOServicePool destruct" << endl;
}

