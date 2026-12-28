#ifndef DICTIONARY_KEY_ITERATOR_TPP
#define DICTIONARY_KEY_ITERATOR_TPP

#include <utility>

#include "../../../headers/Iterators/DictIterators/DictionaryKeyIterator.hpp"

/* Конструктор */
template <class K, class V>
DictionaryKeyIterator<K, V>::DictionaryKeyIterator(UniquePtr<Iterator<KeyValue<K, V>>> iterator)
    : entries(std::move(iterator)) {}


/* Проверка наличия следующего ключа */
template <class K, class V>
bool DictionaryKeyIterator<K, V>::HasNext() const {
    return entries->HasNext();
}


/* Получение следующего ключа */
template <class K, class V>
const K& DictionaryKeyIterator<K, V>::Next() {
    return entries->Next().key;
}

#endif /* DICTIONARY_KEY_ITERATOR_TPP */