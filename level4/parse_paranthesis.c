/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_paranthesis.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yosherau <yosherau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 10:31:36 by yosherau          #+#    #+#             */
/*   Updated: 2026/01/31 13:29:55 by yosherau         ###   ########.fr       */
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
		MULT,
		DIV,
        VAL
    }   type;
    int val;
	struct node	*left;
	struct node	*right;
}	node;

node	*parse_expr_internal(char **s);

int		eval_tree(node *tree)
{
	if (tree->type == VAL)
		return (tree->val);
	else if (tree->type == ADD)
		return(eval_tree(tree->left) + eval_tree(tree->right));
	else if (tree->type == SUBT)
		return(eval_tree(tree->left) - eval_tree(tree->right));
	else if (tree->type == MULT)
		return(eval_tree(tree->left) * eval_tree(tree->right));
	else
		return(eval_tree(tree->left) / eval_tree(tree->right));
}

void	unexpected(char c)
{
	if (c)
		printf("Unexpected token '%c'\n", c);
	else
		printf("Unexpected end of input\n");
}

void	destroy_tree(node *tree)
{
	if (!tree)
		return ;
	if (tree->type != VAL)
	{
		destroy_tree(tree->left);
		destroy_tree(tree->right);
	}
	free(tree);
}

node	*parse_factor(char **s)
{
	int	value = 0;
	
	if (**s == '(')
	{
		(*s)++;
		node	*expr = parse_expr_internal(s);
		if (!expr)
			return (NULL);
		if (**s != ')')
		{
			unexpected(**s);
			destroy_tree(expr);
			return (NULL);
		}
		(*s)++;
		return (expr);
	}
	if (isdigit(**s))
	{
		node	*new = malloc(sizeof(node));
		if (!new)
			return (NULL);
		value = (value * 10) + (**s - '0');
		(*s)++;
		new->type = VAL;
		new->val = value;
		new->left = NULL;
		new->right = NULL;
		return (new);
	}
	else
	{
		unexpected(**s);
		return (NULL);
	}
}

node	*parse_term(char **s)
{
	char	op;
	node	*left = parse_factor(s);
	if (!left)
		return (NULL);
	while (**s == '*' || **s == '/')
	{
		op = **s;
		(*s)++;
		node	*right = parse_factor(s);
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
		if (op == '*')
			new->type = MULT;
		else if (op == '/')
			new->type = DIV;
		new->left = left;
		new->right = right;
		new->val = 0;
		left = new;
	}
	return (left);
}

node	*parse_expr_internal(char **s)
{
	char	op;
	
	node	*left = parse_term(s);
	if (!left)
		return (NULL);
	while (**s == '+' || **s == '-')
	{
		op = **s;
		(*s)++;
		node	*right = parse_term(s);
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