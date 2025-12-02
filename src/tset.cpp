// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tset.cpp - Copyright (c) Гергель В.П. 04.10.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Множество - реализация через битовые поля


#include "tset.h"

// Fake variables used as placeholders in tests
static const int FAKE_INT = -1;
static TBitField FAKE_BITFIELD(1);
static TSet FAKE_SET(1);

TSet::TSet(int mp) : MaxPower(mp), BitField(mp)
{
    if (mp <= 0) {
        throw - 2;
    }
}

// конструктор копирования
TSet::TSet(const TSet& s) : MaxPower(s.MaxPower), BitField(s.BitField)
{
    if (s.MaxPower <= 0) {
        throw - 2;
    }
}

// конструктор преобразования типа
TSet::TSet(const TBitField& bf) : MaxPower(bf.GetLength()), BitField(bf)
{
    if (bf.GetLength() <= 0) {
        throw - 2;
    }
}

TSet::operator TBitField()
{
    return BitField;
}

int TSet::GetMaxPower(void) const // получить макс. к-во эл-тов
{
    return MaxPower;
}

int TSet::IsMember(const int Elem) const // элемент множества?
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw - 2;
    }

    return BitField.GetBit(Elem);
}

void TSet::InsElem(const int Elem) // включение элемента множества
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw - 2;
    }

    BitField.SetBit(Elem);
}

void TSet::DelElem(const int Elem) // исключение элемента множества
{
    if (Elem < 0 || Elem >= MaxPower) {
        throw - 2;
    }

    BitField.ClrBit(Elem);
}

// теоретико-множественные операции

TSet& TSet::operator=(const TSet& s) // присваивание
{
    if (this != &s) {
        MaxPower = s.MaxPower;
        BitField = s.BitField;
    }
    return *this;
}

int TSet::operator==(const TSet& s) const // сравнение
{
    return (MaxPower == s.MaxPower) && (BitField == s.BitField);
}

int TSet::operator!=(const TSet& s) const // сравнение
{
    return !(*this == s);
}

TSet TSet::operator+(const TSet& s) // объединение
{
    int resSize = MaxPower;
    if (s.MaxPower > MaxPower) {
        resSize = s.MaxPower;
    }

    TSet res(resSize);
    res.BitField = BitField | s.BitField;

    return res;
}

TSet TSet::operator+(const int Elem) // объединение с элементом
{
    if (Elem < 0) {
        throw - 2;
    }

    int newSize = MaxPower;
    if (Elem > MaxPower) {
        newSize = Elem;
    }
    TSet res(newSize);
    res.BitField = BitField;
    res.BitField.SetBit(Elem);

    return res;
}

TSet TSet::operator-(const int Elem) // разность с элементом
{
    if (Elem < 0 || Elem > MaxPower) {
        throw - 2;
    }

    TSet res(*this);
    res.BitField.ClrBit(Elem);

    return res;
}

TSet TSet::operator*(const TSet& s) // пересечение
{
    int resSize = MaxPower;
    if (s.MaxPower > MaxPower) {
        resSize = s.MaxPower;
    }
    TSet res(resSize);

    res.BitField = BitField & s.BitField;

    return res;
}

TSet TSet::operator~(void) // дополнение
{
    TSet res(MaxPower);
    res.BitField = ~BitField;

    return res;
}

// перегрузка ввода/вывода

istream& operator>>(istream& istr, TSet& s) // ввод
{
    for (int i = 0; i < s.MaxPower; i++) {
        int val;
        istr >> val;

        if (val != 0) {
            s.BitField.SetBit(i);
        }
        else {
            s.BitField.ClrBit(i);
        }
    }

    return istr;
}

ostream& operator<<(ostream& ostr, const TSet& s) // вывод
{
    for (int i = 0; i < s.MaxPower; i++) {
        if (s.BitField.GetBit(i)) {
            ostr << i << " ";
        }
    }

    return ostr;
}
