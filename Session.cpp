#include "Session.h"
#include "Server.h"
#include "LogicSystem.h"
void Session::start() {
	memset(_data, 0, MAX_LENGTH);
	sock.async_read_some(asio::buffer(_data, MAX_LENGTH), std::bind(&Session::handle_read, this, std::placeholders::_1, std::placeholders::_2,shared_from_this()));
   
}
void Session::handle_read(const boost::system::error_code& error, size_t bytes_transferred, std::shared_ptr<Session> self_shared) {
	if (!error) {
        //已经移动的字符数
        int copy_len = 0;
        while (bytes_transferred > 0) {
            if (!_b_head_parse) {
                //收到的数据不足头部大小（4字节：2字节msg_id + 2字节data_len）
                if (bytes_transferred + _recv_head_node->cur_len < HEAD_TOTAL_LEN) {
                    memcpy(_recv_head_node->_msg + _recv_head_node->cur_len, _data + copy_len, bytes_transferred);
                    _recv_head_node->cur_len += bytes_transferred;
                    ::memset(_data, 0, MAX_LENGTH);
                   sock.async_read_some(boost::asio::buffer(_data, MAX_LENGTH),
                        std::bind(&Session::handle_read, this, std::placeholders::_1, std::placeholders::_2, shared_from_this()));
                    return;
                }
                //收到的数据比头部多
                //头部剩余未复制的长度
                int head_remain = HEAD_TOTAL_LEN - _recv_head_node->cur_len;
                memcpy(_recv_head_node->_msg + _recv_head_node->cur_len, _data + copy_len, head_remain);
                //更新已处理的data长度和剩余未处理的长度
                copy_len += head_remain;
                bytes_transferred -= head_remain;
                //获取头部数据
                // 解析4字节头：2字节msg_id + 2字节数据长度（网络序）
                short msg_id_net = 0;
                short data_len_net = 0;
                memcpy(&msg_id_net, _recv_head_node->_msg, HEAD_ID_LEN);
                memcpy(&data_len_net, _recv_head_node->_msg + HEAD_ID_LEN, HEAD_DATA_LEN);
                short msg_id = boost::asio::detail::socket_ops::network_to_host_short(msg_id_net);
                short data_len = boost::asio::detail::socket_ops::network_to_host_short(data_len_net);
                std:: cout << "msg_id=" << msg_id << ", data_len=" << data_len << std::endl;
                //头部长度非法
                if (data_len <= 0 || data_len > MAX_LENGTH) {
                    std::cout << "invalid data length is " << data_len << std::endl;
                    server->ClearSession(this->getuuid());
                    return;
                }
                _recv_msg_node = std::make_shared<RecvNode>(data_len + HEAD_TOTAL_LEN, msg_id);
                //消息的长度小于头部规定的长度，说明数据未收全，则先将部分消息放到接收节点里
                if (bytes_transferred < data_len) {
                    memcpy(_recv_msg_node->_msg + _recv_msg_node->cur_len, _data + copy_len, bytes_transferred);
                    _recv_msg_node->cur_len += bytes_transferred;
                    ::memset(_data, 0, MAX_LENGTH);
                   sock.async_read_some(boost::asio::buffer(_data, MAX_LENGTH),
                        std::bind(&Session::handle_read, this, std::placeholders::_1, std::placeholders::_2, shared_from_this()));
                    //头部处理完成
                    _b_head_parse = true;
                    return;
                }
                memcpy(_recv_msg_node->_msg + _recv_msg_node->cur_len, _data + copy_len, data_len);
                _recv_msg_node->cur_len += data_len;
                copy_len += data_len;
                bytes_transferred -= data_len;
                _recv_msg_node->_msg[_recv_msg_node->total_len] = '\0';
                std::cout << "receive data is " << _recv_msg_node->_msg << std::endl;
                //此处可以调用Send发送测试
                //单例逻辑类
                LogicSystem::GetInstance()->PostMsgToQue(std::make_shared<LogicNode>(shared_from_this(), _recv_msg_node));
                //继续轮询剩余未处理数据
                _b_head_parse = false;
                _recv_head_node->clear();
                if (bytes_transferred <= 0) {
                    ::memset(_data, 0, MAX_LENGTH);
                    sock.async_read_some(boost::asio::buffer(_data, MAX_LENGTH),
                        std::bind(&Session::handle_read, this, std::placeholders::_1, std::placeholders::_2, shared_from_this()));
                    return;
                }
                continue;
            }
            //已经处理完头部，处理上次未接受完的消息数据
            //检查_recv_msg_node是否已初始化
            if (!_recv_msg_node) {
                std::cout << "Error: _recv_msg_node is null when _b_head_parse is true" << std::endl;
                server->ClearSession(this->getuuid());
                return;
            }
            //接收的数据仍不足剩余未处理的
            int remain_msg = _recv_msg_node->total_len - _recv_msg_node->cur_len;
            if (bytes_transferred < remain_msg) {
                memcpy(_recv_msg_node->_msg + _recv_msg_node->cur_len, _data + copy_len, bytes_transferred);
                _recv_msg_node->cur_len += bytes_transferred;
                ::memset(_data, 0, MAX_LENGTH);
                sock.async_read_some(boost::asio::buffer(_data, MAX_LENGTH),
                    std::bind(&Session::handle_read, this, std::placeholders::_1, std::placeholders::_2, shared_from_this()));
                return;
            }
            memcpy(_recv_msg_node->_msg + _recv_msg_node->cur_len, _data + copy_len, remain_msg);
            _recv_msg_node->cur_len += remain_msg;
            bytes_transferred -= remain_msg;
            copy_len += remain_msg;
            _recv_msg_node->_msg[_recv_msg_node->total_len] = '\0';
            std::cout << "receive data is " << _recv_msg_node->_msg <<std:: endl;
            //此处可以调用Send发送测试
            Send(_recv_msg_node->_msg, _recv_msg_node->total_len);
            //继续轮询剩余未处理数据
            _b_head_parse = false;
            _recv_head_node->clear();
            if (bytes_transferred <= 0) {
                ::memset(_data, 0, MAX_LENGTH);
                sock.async_read_some(boost::asio::buffer(_data, MAX_LENGTH),
                    std::bind(&Session::handle_read, this, std::placeholders::_1, std::placeholders::_2, shared_from_this())); 
                return;
            }
            continue;
        }
	}
	else { 
		std::cout << "handle read failed, error is " << error.what() <<std:: endl;
		this->server->ClearSession(this->getuuid());
	    }
}
void Session::handle_write(const boost::system::error_code& error, std::shared_ptr<Session> self_shared) {
	if (!error) {
		std::lock_guard<std::mutex> lock(_send_lock);
		send_que.pop();
		if (send_que.size()>0) {
			auto msg = send_que.front();
			sock.async_write_some(asio::buffer(msg->_msg, msg->total_len), std::bind(&Session::handle_write, this, std::placeholders::_1,self_shared));
		}
		//memset(buf, 0, max_length);
		//sock.async_read_some(asio::buffer(buf, max_length), std::bind(&Session::handle_read, this, std::placeholders::_1, std::placeholders::_2,self_shared));
	}
	else this->server->ClearSession(this->getuuid());

}
std::string Session::getuuid() {

	return uuid;
}

void Session::Send(std::string msg, short msgid) {
    std::lock_guard<std::mutex> lock(_send_lock);
    int send_que_size = send_que.size();
    if (send_que_size > MAX_SENDQUE) {
        std::cout << "session: " << uuid << " send que fulled, size is " << MAX_SENDQUE << std::endl;
        return;
    }

    send_que.push(std::make_shared<SendNode>(msg.c_str(), msg.length(), msgid));
    if (send_que_size > 0) {
        return;
    }
    auto& msgnode = send_que.front();
    asio::async_write(sock, asio::buffer(msgnode->_msg, msgnode->total_len),
        std::bind(&Session::handle_write, this, std::placeholders::_1, shared_from_this()));
}
void Session::Send(char* msg, short max_length, short msgid) {
    std::lock_guard<std::mutex> lock(_send_lock);
    int send_que_size = send_que.size();
    if (send_que_size > MAX_SENDQUE) {
        std::cout << "session: " << uuid << " send que fulled, size is " << MAX_SENDQUE << std::endl;
        return;
    }
    send_que.push(std::make_shared<SendNode>(msg, max_length, msgid));
    if (send_que_size > 0) {
        return;
    }
    auto& msgnode = send_que.front();
    boost::asio::async_write(sock, boost::asio::buffer(msgnode->_msg, msgnode->total_len),
        std::bind(&Session::handle_write, this, std::placeholders::_1, shared_from_this()));
}
LogicNode::LogicNode(std::shared_ptr<Session>  session,std::shared_ptr<RecvNode> recvnode):_session(session), _recvnode(recvnode)
{

}
