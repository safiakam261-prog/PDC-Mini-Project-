#include "search_core.hpp"
#include "socket_protocol.hpp"
#include <netdb.h>
#include <sstream>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc,char** argv) {
    if(argc!=3) { std::cerr<<"Usage: "<<argv[0]<<" <server-host> <port>\n"; return 2; }
    const std::string host=argv[1], port=argv[2];
    addrinfo hints{}; hints.ai_family=AF_UNSPEC; hints.ai_socktype=SOCK_STREAM;
    addrinfo* address=nullptr;
    if(getaddrinfo(host.c_str(),port.c_str(),&hints,&address)!=0) { std::cerr<<"Could not resolve server host\n"; return 1; }
    int fd=-1;
    for(addrinfo* p=address;p;p=p->ai_next) {
        fd=socket(p->ai_family,p->ai_socktype,p->ai_protocol);
        if(fd>=0 && connect(fd,p->ai_addr,p->ai_addrlen)==0) break;
        if(fd>=0) close(fd); fd=-1;
    }
    freeaddrinfo(address);
    if(fd<0) { std::cerr<<"Could not connect to server\n"; return 1; }
    std::string term,count_line;
    if(!receive_line(fd,term)||!receive_line(fd,count_line)) { close(fd); std::cerr<<"Could not receive assignment\n"; return 1; }
    std::size_t count=0;
    try { count=static_cast<std::size_t>(std::stoull(count_line)); } catch(...) { close(fd); return 1; }
    try {
        for(std::size_t i=0;i<count;++i) {
            std::string path;
            if(!receive_string(fd,path)) throw std::runtime_error("Invalid file assignment");
            const auto result=search_one_file(path,term);
            std::ostringstream line; line<<result.occurrences<<' '<<result.matching_lines<<' '<<result.bytes;
            if(!send_line(fd,line.str())) throw std::runtime_error("Could not return file result");
        }
    } catch(const std::exception& e) { std::cerr<<"Worker error: "<<e.what()<<'\n'; close(fd); return 1; }
    close(fd);
}
