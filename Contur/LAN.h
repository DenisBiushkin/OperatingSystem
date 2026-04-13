#include <iostream>
using namespace std;

//class LAN
//{
//public:
//	LAN() {}
//
//	void sendData(int data)
//	{
//		cout << "LAN send: data = " << data << endl;
//	}
//
//private:
//protected:
//};

class LAN
{
public:
	LAN() {
		this->lanInput = new int[2];
		this->lanInput[0] = -1;
		this->lanInput[1] = 5;
	}

	void sendData(int data)
	{
		cout << "LAN send: data = " << data << endl;
	}

	void sendData(int data, int port)
	{
		cout << "LAN " << port << " send: data = " << data << endl;
	}

	int recvData(int port)
	{
		cout << "LAN " << port << " recv: data = " << this->lanInput[port] << endl;
		return this->lanInput[port];
	}

private:
	int* lanInput;
protected:
};