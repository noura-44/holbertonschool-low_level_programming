#include "main.h"

/**
 * length - Returns the length of a string
 * @s: The string
 *
 * Return: String length
 */
int length(char *s)
{
	if (*s == '\0')
		return (0);

	return (1 + length(s + 1));
}

/**
 * check - Compares characters
 * @s: The string
 * @start: First index
 * @end: Last index
 *
 * Return: 1 if palindrome, otherwise 0
 */
int check(char *s, int start, int end)
{
	if (start >= end)
		return (1);

	if (s[start] == s[end])
		return (check(s, start + 1, end - 1));

	return (0);
}

/**
 * is_palindrome - Checks if a string is a palindrome
 * @s: The string
 *
 * Return: 1 if palindrome, otherwise 0
 */
int is_palindrome(char *s)
{
	return (check(s, 0, length(s) - 1));
}
