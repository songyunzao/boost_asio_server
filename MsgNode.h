#pragma once
#include<iostream>
#include<string>
#include<memory>
#include<boost/asio.hpp>
const int RECEIVE =1024;
#define MAX_LENGTH  1024*2
#define HEAD_LENGTH 2
#define HEAD_ID_LEN 2
#define HEAD_TOTAL_LEN 4
#define HEAD_DATA_LEN 2
class LogicSystem;
class MsgNode
{
	friend class CSession;
public:
	MsgNode(short length):total_len(length),cur_len(0) {
		_msg = new char[total_len+1];
		_msg[total_len] = '\0';
	}
	~MsgNode() {
		delete[]_msg;
	}
	void clear() {
		memset(_msg, 0, total_len);
		cur_len = 0;
	}
	char* _msg;//�׵�ַ
	short total_len;//�ܳ���
	int cur_len;//��ǰ���ͣ����ճ���
};
class RecvNode :public MsgNode {
public:
	RecvNode(short max_len, short msg_id);
	short _msg_id;
};
class SendNode :public MsgNode {
public:
	SendNode(const char* msg, short max_len, short msg_id);
	short _msg_id;
};

