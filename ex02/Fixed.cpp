/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrojouan <mrojouan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/29 11:02:29 by mrojouan          #+#    #+#             */
/*   Updated: 2026/07/02 15:02:17 by mrojouan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"

Fixed::Fixed(void)
{
	std::cout << "Default constructor called" << std::endl;
	this->fp_RawValue = 0;
}

Fixed::Fixed(const int value)
{
	std::cout << "Int constructor called" << std::endl;
	fp_RawValue = value << fractionalBits;
}

Fixed::Fixed(const float value)
{
	int tmp;

	std::cout << "Float constructor called" << std::endl;
	tmp = roundf(value * (1 << fractionalBits));
	fp_RawValue = tmp;
}

Fixed::Fixed(const Fixed& copy)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = copy;
}

Fixed& Fixed::operator=(const Fixed& copy)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &copy)
        this->fp_RawValue = copy.getRawBits();
    return *this;
}

Fixed::~Fixed(void)
{
	std::cout << "Destructor called" << std::endl;
}

int Fixed::toInt(void) const
{
	return (fp_RawValue >> fractionalBits);
}

float Fixed::toFloat(void) const
{
	return ((float)fp_RawValue / (1 << fractionalBits));
}

void Fixed::setRawBits(int const raw)
{
	std::cout << "setRawBits member function called" << std::endl;
	this->fp_RawValue = raw;
}

int Fixed::getRawBits(void) const
{
	std::cout << "getRawBits member function called" << std::endl;
	return fp_RawValue;
}

bool Fixed::operator>(const Fixed& other) const
{
    return (this->fp_RawValue > other.fp_RawValue);
}

bool Fixed::operator<(const Fixed& other) const
{
    return (this->fp_RawValue < other.fp_RawValue);
}

bool Fixed::operator>=(const Fixed& other) const
{
    return (this->fp_RawValue >= other.fp_RawValue);
}

bool Fixed::operator<=(const Fixed& other) const
{
    return (this->fp_RawValue <= other.fp_RawValue);
}

bool Fixed::operator==(const Fixed& other) const
{
    return (this->fp_RawValue == other.fp_RawValue);
}

bool Fixed::operator!=(const Fixed& other) const
{
    return (this->fp_RawValue != other.fp_RawValue);
}

Fixed Fixed::operator+(const Fixed& other) const
{
    Fixed result;

    result.setRawBits(this->fp_RawValue + other.fp_RawValue);
    return result;
}

Fixed Fixed::operator-(const Fixed& other) const
{
    Fixed result;

    result.setRawBits(this->fp_RawValue - other.fp_RawValue);
    return result;
}

Fixed Fixed::operator*(const Fixed& other) const
{
    Fixed result;

    result.setRawBits(
        (this->fp_RawValue * other.fp_RawValue) >> fractionalBits
    );
    return result;
}

Fixed Fixed::operator/(const Fixed& other) const
{
    Fixed result;

    result.setRawBits(
        (this->fp_RawValue << fractionalBits) / other.fp_RawValue
    );
    return result;
}

Fixed& Fixed::operator++()
{
    this->fp_RawValue += 1;
    return *this;
}

Fixed Fixed::operator++(int)
{
    Fixed temp(*this);
    this->fp_RawValue += 1;
    return temp;
}

Fixed& Fixed::operator--()
{
    this->fp_RawValue -= 1;
    return *this;
}

Fixed Fixed::operator--(int)
{
    Fixed temp(*this);
    this->fp_RawValue -= 1;
    return temp;
}

Fixed& Fixed::min(Fixed& a, Fixed& b)
{
    if (a < b)
        return a;
    return b;
}

const Fixed& Fixed::min(const Fixed& a, const Fixed& b)
{
	if (a < b)
		return a;
	return b;
}

Fixed& Fixed::max(Fixed& a, Fixed& b)
{
    if (a > b)
        return a;
    return b;
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b)
{
    if (a > b)
        return a;
    return b;
}

std::ostream& operator<<(std::ostream& out, const Fixed& fixed)
{
    out << fixed.toFloat();
    return (out);
}
