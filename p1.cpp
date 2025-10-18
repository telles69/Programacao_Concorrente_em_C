#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <ctime>
#include <thread>
#include <vector>
#include <mutex>
#include <random> 

using namespace std;

mutex mtx_leitura_arquivo;
mutex mtx_escrita_log;

string simular_chamada_api(const string& id) {

    thread_local mt19937 gen(random_device{}());
    thread_local uniform_real_distribution<double> dist(1.0, 1000.0);

    // Gera um valor aleatório
    double valor_aleatorio = dist(gen);

    return "{\"id\":" + id + ",\"status\":\"ok\",\"valor\":" + to_string(valor_aleatorio) + "}";
}

void worker(int thread_id, ifstream& in_file, ofstream& out_file) {
    string id_processado;

    while (true) {
        {
            lock_guard<mutex> lock(mtx_leitura_arquivo);
            if (!getline(in_file, id_processado)) {
                break;
            }
        }

        if (id_processado.empty()) continue;

        string resposta_json = simular_chamada_api(id_processado);

        auto agora = chrono::system_clock::now();
        time_t data_execucao = chrono::system_clock::to_time_t(agora);
        char buffer_data[20];
        strftime(buffer_data, sizeof(buffer_data), "%Y-%m-%d %H:%M:%S", localtime(&data_execucao));

        {
            lock_guard<mutex> lock(mtx_escrita_log);
            out_file << buffer_data << ", "
                     << "Thread " << thread_id << ", "
                     << id_processado << ", "
                     << resposta_json << endl;
        }
    }
}

int main() {
    const int NUM_THREADS = 5;
    vector<thread> threads;

    ifstream arquivo_entrada("ids.txt");
    ofstream arquivo_log("logs", ios::app);

    if (!arquivo_entrada.is_open() || !arquivo_log.is_open()) {
        cerr << "Erro ao abrir arquivos." << endl;
        return 1; 
    }
    
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back(worker, i + 1, ref(arquivo_entrada), ref(arquivo_log));
    }

    for (auto& t : threads) {
        t.join();
    }

    arquivo_entrada.close();
    arquivo_log.close();

    cout << "Processo P1 concluido com sucesso." << endl;
    
    return 0; 
}