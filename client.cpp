#include <iostream>

#include <thrift/protocol/TBinaryProtocol.h>
#include <thrift/transport/TSocket.h>
#include <thrift/transport/TTransportUtils.h>

#include "SomeName.h"

using namespace apache::thrift;
using namespace apache::thrift::protocol;
using namespace apache::thrift::transport;

using namespace qc;

int main() {
    std::shared_ptr<TTransport> socket(new TSocket("127.0.0.1", 9090));
    std::shared_ptr<TTransport> transport(new TBufferedTransport(socket));
    std::shared_ptr<TProtocol> protocol(new TBinaryProtocol(transport));
    SomeNameClient client(protocol);

    try {
        transport->open();

        client.method("ABC", 42);

        transport->close();
    } catch (TException& tx) {
        std::cout << "ERROR: " << tx.what() << '\n';
    }
}