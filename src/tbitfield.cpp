// ННГУ, ВМК, Курс "Методы программирования-2", С++, ООП
//
// tbitfield.cpp - Copyright (c) Гергель В.П. 07.05.2001
//   Переработано для Microsoft Visual Studio 2008 Сысоевым А.В. (19.04.2015)
//
// Битовое поле
#include "tbitfield.h"

// Fake variables used as placeholders in tests
static const int FAKE_INT = -1;
static TBitField FAKE_BITFIELD(1);

TBitField::TBitField(int len)
{
    if (len <= 0) {
        throw - 1;
    }

    BitLen = len;
    MemLen = (BitLen + sizeof(TELEM) * 8 - 1) / (sizeof(TELEM) * 8);
    pMem = new TELEM[MemLen];
    for (int i = 0; i < MemLen; i++) {
        pMem[i] = 0;
    }
}

TBitField::TBitField(const TBitField& bf) // конструктор копирования
{
    BitLen = bf.BitLen;
    MemLen = bf.MemLen;
    pMem = new TELEM[MemLen];

    for (int i = 0; i < MemLen; i++) {
        pMem[i] = bf.pMem[i];
    }
}

TBitField::~TBitField()
{
    delete[] pMem;
}

int TBitField::GetMemIndex(const int n) const // индекс Мем для бита n
{
    if ((n < 0) || n >= BitLen) {
        throw - 1;
    }

    return n / (sizeof(TELEM) * 8);
}

TELEM TBitField::GetMemMask(const int n) const // битовая маска для бита n
{
    if ((n < 0) || n >= BitLen) {
        throw - 1;
    }

    int bitPos = n % (sizeof(TELEM) * 8);
    return TELEM(1) << bitPos;
}

// доступ к битам битового поля

int TBitField::GetLength(void) const // получить длину (к-во битов)
{
    return BitLen;
}

void TBitField::SetBit(const int n) // установить бит
{
    if ((n < 0) || n >= BitLen) {
        throw - 1;
    }

    int index = GetMemIndex(n);
    TELEM mask = GetMemMask(n);

    pMem[index] |= mask;

}

void TBitField::ClrBit(const int n) // очистить бит
{
    if ((n < 0) || n >= BitLen) {
        throw - 1;
    }

    int index = GetMemIndex(n);
    TELEM mask = GetMemMask(n);

    pMem[index] &= ~mask;
}

int TBitField::GetBit(const int n) const // получить значение бита
{
    if ((n < 0) || n >= BitLen) {
        throw - 1;
    }

    int index = GetMemIndex(n);
    TELEM mask = GetMemMask(n);

    return (pMem[index] & mask) != 0;
}

// битовые операции

TBitField& TBitField::operator=(const TBitField& bf) // присваивание
{
    if (this != &bf) {
        delete[] pMem;

        BitLen = bf.BitLen;
        MemLen = bf.MemLen;
        pMem = new TELEM[MemLen];

        for (int i = 0; i < MemLen; i++) {
            pMem[i] = bf.pMem[i];
        }
        return *this;
    }
}

int TBitField::operator==(const TBitField& bf) const // сравнение
{
    if (BitLen != bf.BitLen) {
        return 0;
    }

    for (int i = 0; i < MemLen; i++) {
        if (pMem[i] != bf.pMem[i]) {
            return 0;
        }
    }

    return 1;
}

int TBitField::operator!=(const TBitField& bf) const // сравнение
{
    return !(*this == bf);
}

TBitField TBitField::operator|(const TBitField& bf) // операция "или"
{
    int maxlen = BitLen;
    if (bf.BitLen > maxlen) {
        maxlen = bf.BitLen;
    }

    TBitField result(maxlen);

    int minlen = MemLen;
    if (bf.MemLen < minlen) {
        minlen = bf.MemLen;
    }

    for (int i = 0; i < minlen; i++) {
        result.pMem[i] = pMem[i] | bf.pMem[i];
    }

    if (MemLen > bf.MemLen) {
        for (int i = minlen; i < MemLen; i++) {
            result.pMem[i] = pMem[i];
        }
    }
    else {
        for (int i = minlen; i < bf.MemLen; i++) {
            result.pMem[i] = bf.pMem[i];
        }
    }

    return result;
}

TBitField TBitField::operator&(const TBitField& bf) // операция "и"
{
    int maxlen = BitLen;
    if (bf.BitLen > maxlen) {
        maxlen = bf.BitLen;
    }

    TBitField result(maxlen);

    int minlen = MemLen;
    if (bf.MemLen < minlen) {
        minlen = bf.MemLen;
    }

    for (int i = 0; i < minlen; i++) {
        result.pMem[i] = pMem[i] & bf.pMem[i];
    }

    return result;

}

TBitField TBitField::operator~(void) // отрицание
{
    TBitField result(BitLen);

    for (int i = 0; i < MemLen; i++) {
        result.pMem[i] = ~pMem[i];
    }

    if (MemLen > 0) {
        int extrabits = BitLen % (sizeof(TELEM) * 8);
        if (extrabits > 0) {
            TELEM mask = (TELEM(1) << extrabits) - 1;
            result.pMem[MemLen - 1] &= mask;
        }
    }
    return result;
}

// ввод/вывод

istream& operator>>(istream& istr, TBitField& bf) // ввод
{
    for (int i = 0; i < bf.GetLength(); i++) {
        int bitval;
        istr >> bitval;

        if (bitval == 1) {
            bf.SetBit(i);
        }
        else {
            bf.ClrBit(i);
        }
    }
    return istr;
}

ostream& operator<<(ostream& ostr, const TBitField& bf) // вывод
{
    for (int i = 0; i < bf.GetLength(); i++) {
        ostr << bf.GetBit(i);
    }
    return ostr;
}
