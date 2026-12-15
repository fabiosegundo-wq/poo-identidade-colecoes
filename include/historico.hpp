#pragma once
#include "colecoes.hpp"
#include <vector>

// Histórico de UM sensor. Repetições são ocorrências, não duplicatas de cadastro.
class Historico {
    std::vector<Medicao> leituras_;
public:
    void registrar(const Medicao& leitura) { leituras_.push_back(leitura); }
    std::size_t quantidade() const { return leituras_.size(); }
    std::vector<Medicao> ultimas(std::size_t limite) const {
        // Limita antes de subtrair: size() - limite com limite maior daria
        // estouro de size_t (numero enorme). Com limite 0, inicio == end().
        const std::size_t quantos = limite < leituras_.size() ? limite : leituras_.size();
        const auto inicio = leituras_.end() - static_cast<std::ptrdiff_t>(quantos);
        // Novo vetor com copias, na ordem de chegada; o historico nao muda.
        return std::vector<Medicao>(inicio, leituras_.end());
    }
};
