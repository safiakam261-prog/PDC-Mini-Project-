#include "search_core.hpp"
#include "socket_protocol.hpp"
#include <arpa/inet.h>
#include <chrono>
#include <netinet/in.h>
#include <sstream>
#include <numeric>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char** argv) {
    if (argc != 5) {
        std::cerr << "Usage: " << argv[0] << " <directory> <whole-word> <port> <workers>\n";
        return 2;
    }
    const std::string directory=argv[1], term=argv[2];
    const int port=std::stoi(argv[3]), workers=std::stoi(argv[4]);
    if (!valid_term(term) || port<1 || port>65535 || workers<1 || workers>128) {
        std::cerr << "Invalid term, port, or worker count.\n"; return 2;
    }
    int server=-1;
    std::vector<int> clients;
    try {
        const auto files=list_text_files(directory);
        std::vector<FileResult> results(files.size());
        for (std::size_t i=0;i<files.size();++i) results[i].path=files[i];
        server=::socket(AF_INET,SOCK_STREAM,0);
        if(server<0) throw std::runtime_error("Could not create server socket");
        int yes=1; setsockopt(server,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof(yes));
        sockaddr_in addr{}; addr.sin_family=AF_INET; addr.sin_addr.s_addr=htonl(INADDR_ANY); addr.sin_port=htons(port);
        if(bind(server,reinterpret_cast<sockaddr*>(&addr),sizeof(addr))<0) throw std::runtime_error("Could not bind port");
        if(listen(server,workers)<0) throw std::runtime_error("Could not listen on port");
        std::cout << "READY port=" << port << " workers=" << workers << std::endl;
        for(int w=0;w<workers;++w) {
            int fd=accept(server,nullptr,nullptr);
            if(fd<0) throw std::runtime_error("Worker connection failed");
            clients.push_back(fd);
        }
        const auto start=std::chrono::steady_clock::now();
        std::vector<std::vector<std::size_t>> assignments(workers);
        std::vector<std::uint64_t> assigned_bytes(workers,0);
        std::vector<std::size_t> order(files.size());
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](std::size_t a,std::size_t b) {
            return fs::file_size(files[a])>fs::file_size(files[b]);
        });
        for(std::size_t file_index:order) {
            const int worker=static_cast<int>(std::min_element(assigned_bytes.begin(),assigned_bytes.end())-assigned_bytes.begin());
            assignments[worker].push_back(file_index);
            assigned_bytes[worker]+=fs::file_size(files[file_index]);
        }
        for(int w=0;w<workers;++w) {
            if(!send_line(clients[w],term) || !send_line(clients[w],std::to_string(assignments[w].size())))
                throw std::runtime_error("Failed to send the work assignment");
            for(std::size_t i:assignments[w])
                if(!send_string(clients[w],files[i])) throw std::runtime_error("Failed to send a file path");
        }
        for(int w=0;w<workers;++w) {
            for(std::size_t i:assignments[w]) {
                std::string line;
                if(!receive_line(clients[w],line)) throw std::runtime_error("Worker disconnected before returning results");
                std::istringstream in(line);
                if(!(in>>results[i].occurrences>>results[i].matching_lines>>results[i].bytes))
                    throw std::runtime_error("Worker returned an invalid result");
            }
            close(clients[w]); clients[w]=-1;
        }
        const auto stop=std::chrono::steady_clock::now();
        const double elapsed=std::chrono::duration<double,std::milli>(stop-start).count();
        print_results(results,"socket_distributed",workers,elapsed);
    } catch(const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        for(int fd:clients) if(fd>=0) close(fd);
        if(server>=0) close(server);
        return 1;
    }
    if(server>=0) close(server);
}
