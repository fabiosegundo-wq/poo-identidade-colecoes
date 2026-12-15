from dataclasses import dataclass
from typing import Generic, TypeVar
from identidade import IdSensor


@dataclass(frozen=True)
class Medicao:
    valor: float
    unidade: str


T = TypeVar("T")


class Catalogo(Generic[T]):
    def __init__(self):
        self._itens: dict[IdSensor, T] = {}

    def inserir(self, id: IdSensor, item: T) -> bool:
        # Verifica antes de atribuir: self._itens[id] = item substituiria o primeiro item.
        if id in self._itens:
            return False
        self._itens[id] = item
        return True

    def buscar(self, id: IdSensor) -> T | None:
        # get consulta sem criar a chave; None indica ausencia.
        return self._itens.get(id)

    def remover(self, id: IdSensor) -> bool:
        # TODO 02: True somente quando uma entrada for removida.
        return False

    def quantidade(self):
        return len(self._itens)

    def ids(self):
        return set(self._itens)
