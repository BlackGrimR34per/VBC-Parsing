/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_multiple_digits.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yosherau <yosherau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 18:23:46 by yosherau          #+#    #+#             */
/*   Updated: 2026/01/30 18:25:38 by yosherau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>

typedef struct node {
    enum {
        ADD,
        MULTI,
        VAL
    }   type;
    int val;
}   node;


// node    *new_node(node n)
// {
//     node *ret = calloc(1, sizeof(n));
//     if (!ret)
//         return (NULL);
//     *ret = n;
//     return (ret);
// }

void    destroy_tree(node *n)
{
   if (n)
	free(n);
}

void    unexpected(char c)
{
    if (c)
        printf("Unexpected token '%c'\n", c);
    else
        printf("Unexpected end of input\n");
}

// int accept(char **s, char c)
// {
//     if (**s)
//     {
//         (*s)++;
//         return (1);
//     }
//     return (0);
// }

// int expect(char **s, char c)
// {
//     if (accept(s, c))
//         return (1);
//     unexpected(**s);
//     return (0);
// }

// //...

node    *parse_expr(char *s)
{
	int	val = 0;
	if (*s == '\0')
	{
		unexpected(*s);
		return (NULL);
	}
	if (!isdigit(*s))
	{
		unexpected(*s);
		return (NULL);
	}
	node	*new = malloc(sizeof(node));
	if (!new)
		return (NULL);
	while (isdigit(*s))
	{
		val = (val * 10) + (*s - '0');
		s++;
	}
	new->val = val;
    if (*s != '\0') 
    {
		unexpected(*s);
        free(new);
        return (NULL);
    }
	return (new);
}

int eval_tree(node *tree)
{
    return (tree->val);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (1);
    node *tree = parse_expr(argv[1]);
    if (!tree)
        return (1);
    printf("%d\n", eval_tree(tree));
    destroy_tree(tree);
}

