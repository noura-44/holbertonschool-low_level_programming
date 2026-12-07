#include "hash_tables.h"

/**
 * hash_table_set - Adds or updates an element
 * @ht: Hash table
 * @key: Key of the element
 * @value: Value of the element
 *
 * Return: 1 on success, 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key,
		const char *value)
{
	unsigned long int index;
	hash_node_t *node;
	char *copy;

	if (ht == NULL || key == NULL || *key == '\0' ||
	    value == NULL || ht->size == 0)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	node = ht->array[index];

	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
		{
			copy = strdup(value);
			if (copy == NULL)
				return (0);
			free(node->value);
			node->value = copy;
			return (1);
		}
		node = node->next;
	}

	node = malloc(sizeof(hash_node_t));
	if (node == NULL)
		return (0);

	node->key = strdup(key);
	node->value = strdup(value);
	if (node->key == NULL || node->value == NULL)
	{
		free(node->key);
		free(node->value);
		free(node);
		return (0);
	}

	node->next = ht->array[index];
	ht->array[index] = node;

	return (1);
}
