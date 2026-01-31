/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_subtraction.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yosherau <yosherau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 18:27:35 by yosherau          #+#    #+#             */
/*   Updated: 2026/01/31 09:01:03 by yosherau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct node {
    enum {
        ADD,
		SUBT,
        VAL
    }   type;
    int val;
	struct node	*left;
	struct node	*right;
}	node;

void	unexpected(char c)
{
    if (c)
        printf("Unexpected token '%c'\n", c);
    else
        printf("Unexpected end of input\n");
}

int		eval_tree(node *tree)
{
	if (tree->type == VAL)
		return (tree->val);
	else if (tree->type == ADD)
		return(eval_tree(tree->left) + eval_tree(tree->right));
	else
		return(eval_tree(tree->left) - eval_tree(tree->right));
}

bool	accept(char **s, char c)
{
	if (**s == c)
	{
		(*s)++;
		return (true);
	}
	return (false);
}

void	destroy_tree(node *tree)
{
	if (!tree)
		return ;
	if (tree->type == ADD || tree->type == SUBT)
	{
		destroy_tree(tree->left);
		destroy_tree(tree->right);
	}
	free(tree);
}

node	*parse_digits(char **s)
{
	node	*left;
	int		value = 0;
	
	if (!isdigit(**s))
	{
		unexpected(**s);
		return (NULL);
	}
	left = malloc(sizeof(node));
	if (!left)
		return (NULL);
	while (isdigit(**s))
	{
		value = (value * 10) + (**s - '0');
		(*s)++;
	}
	left->type = VAL;
	left->val = value;
	left->left = NULL;
	left->right = NULL;
	return (left);
}

node	*parse_expr_internal(char **s)
{
	char	op;
	
	node	*left = parse_digits(s);
	if (!left)
		return (NULL);
	while (**s == '+' || **s == '-')
	{
		op = **s;
		(*s)++;
		node	*right = parse_digits(s);
		if (!right)
		{
			destroy_tree(left);
			return (NULL);
		}
		node	*new = malloc(sizeof(node));
		if (!new)
		{
			destroy_tree(left);
			destroy_tree(right);
			return (NULL);
		}
		if (op == '+')
			new->type = ADD;
		else if (op == '-')
			new->type = SUBT;
		new->left = left;
		new->right = right;
		left = new;
	}
	return (left);
}

node    *parse_expr(char *s)
{
	char	*temp = s;
	node	*tree = parse_expr_internal(&temp);
	if (!tree)
		return (NULL);
	if (*temp)
	{
		unexpected(*temp);
		destroy_tree(tree);
		return (NULL);
	}
	return (tree);
}

int	main(int argc, char *argv[])
{
	if (argc != 2)
		return (EXIT_FAILURE);
	node	*tree = parse_expr(argv[1]);
	if (!tree)
		return (EXIT_FAILURE);
	printf("%d\n", eval_tree(tree));
	destroy_tree(tree);
}