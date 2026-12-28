#ifndef DICTIONARY_KEY_ITERATOR_HPP
#define DICTIONARY_KEY_ITERATOR_HPP

#include "../Iterator.hpp"
#include "../../Pointers/UniquePtr.hpp"
#include "../../KeyValue.hpp"

template <class K, class V>
class DictionaryKeyIterator : public Iterator<K> {
private: 
    /* Итератор по записям словаря */
    UniquePtr<Iterator<KeyValue<K, V>>> entries; 

public: 
    /* Конструктор */
    DictionaryKeyIterator(UniquePtr<Iterator<KeyValue<K, V>>> iterator);

    /* Операции */
    bool HasNext()  const override; 
    const K& Next() override;

};

#include "../../../sources/Iterators/DictIterators/DictionaryKeyIterator.tpp"

#endif /* DICTIONARY_KEY_ITERATOR_HPP */