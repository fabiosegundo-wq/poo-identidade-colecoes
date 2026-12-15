#pragma once
#include "identidade.hpp"
#include <map>
#include <set>

struct Medicao {
    double valor;
    std::string unidade;
};

// Fornecido: T varia o item, preservando a chave e o contrato do catálogo.
template<typename T>
class Catalogo {
    std::map<IdSensor, T> itens_;
public:
    bool inserir(const IdSensor& id, const T& item) {
        // emplace nao substitui: se a chave ja existe (pela ordem de IdSensor),
        // o item guardado fica intacto e o second do resultado vale false.
        return itens_.emplace(id, item).second;
    }
    const T* buscar(const IdSensor& id) const {
        // find nao cria entrada (ao contrario de operator[]); end() indica ausencia.
        const auto it = itens_.find(id);
        if (it == itens_.end()) return nullptr;
        return &it->second;
    }
    bool remover(const IdSensor& id) {
        // erase por chave devolve quantas entradas apagou: 1 se existia, 0 se nao.
        return itens_.erase(id) == 1;
    }
    std::size_t quantidade() const { return itens_.size(); }
    std::set<IdSensor> ids() const {
        std::set<IdSensor> resultado;
        for (const auto& entrada : itens_) resultado.insert(entrada.first);
        return resultado;
    }
};
