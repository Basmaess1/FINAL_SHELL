#include "parsing.h"

char	*ft_strdup(const char *s)
{
	char	*d;
	int		i;

	i = 0;
	d = malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (!d)
	{
		return (0);
	}
	while (s[i])
	{
		d[i] = s[i];
		i++;
	}
	d[i] = '\0';
	return (d);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		i++;
	}
	return (i);
}

char *ft_strndup(const char *s, size_t n)
{
    char *dup;
    size_t i;

    if (!s)
        return (NULL);
    dup = malloc(n + 1);
    if (!dup)
        return (NULL);
    i = 0;
    while (i < n && s[i])
    {
        dup[i] = s[i];
        i++;
    }
    dup[i] = '\0';
    return (dup);
}
int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
static int	len(int n)
{
	int	count;

	count = 0;
	if (n == -2147483648)
		return (11);
	if (n <= 0)
		count++;
	while (n != 0)
	{
		n = n / 10;
		count++;
	}
	return (count);
}

static char	*handle_zero(char *str)
{
	str[0] = '0';
	str[1] = '\0';
	return (str);
}

char	*ft_itoa(int n)
{
	char	*str;
	int		length;
	long	num;

	num = n;
	length = len(n);
	str = (char *)malloc((length + 1) * sizeof(char));
	if (!str)
		return (NULL);
	str[length] = '\0';
	if (num == 0)
		return (handle_zero(str));
	if (num < 0)
	{
		str[0] = '-';
		num = -num;
	}
	while (num > 0)
	{
		str[--length] = (num % 10) + '0';
		num = num / 10;
	}
	return (str);
}

int	ft_isalnum(int c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 48
			&& c <= 57))
		return (1);
	return (0);
}
static char	*ft_strcpy1(char *dest, const char *src)
{
	while (*src)
	{
		*dest++ = *src++;
	}
	return (dest);
}

static char	*ft_strcat1(char *dest, const char *src)
{
	while (*src)
	{
		*dest++ = *src++;
	}
	*dest = '\0';
	return (dest);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	i;
	size_t	j;
	char	*res;

	if (!s1 || !s2)
		return (NULL);
	i = ft_strlen(s1);
	j = ft_strlen(s2);
	res = (char *)malloc(sizeof(char) * (i + j + 1));
	if (!res)
		return (NULL);
	ft_strcpy1(res, s1);
	ft_strcat1(res + i, s2);
	return (res);
}

static int	ft_countwords(char *s, char c)
{
	int	i;
	int	count;
	int	k;

	k = 0;
	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != c && k != 1)
		{
			k = 1;
			count++;
		}
		else if (s[i] == c)
		{
			k = 0;
		}
		i++;
	}
	return (count);
}

static int	lenword(const char *s, char c)
{
	int	i;

	i = 0;
	while (s[i] && s[i] != c)
	{
		i++;
	}
	return (i);
}

static char	**ft_free_split(char **res, int j)
{
	while (j > 0)
		free (res[--j]);
	free(res);
	return (NULL);
}

int	skip_space(char *s, char c, int i)
{
	while (s[i] == c)
		i++;
	return (i);
}

char	**ft_split(const char *s, char c)
{
	char	**res;
	int		i;
	int		k;
	int		j;

	i = 0;
	j = 0;
	if (!s)
		return (NULL);
	res = (char **)malloc(sizeof(char *) * (ft_countwords((char *)s, c) + 1));
	if (!res)
		return (NULL);
	while (j < ft_countwords((char *)s, c))
	{
		k = 0;
		i = skip_space((char *)s, c, i);
		res[j] = (char *)malloc(lenword(s + i, c) + 1);
		if (!(res[j]))
			return (ft_free_split (res, j));
		while (s[i] && s[i] != c)
			res[j][k++] = s[i++];
		res[j++][k] = '\0';
	}
	res[ft_countwords((char *)s, c)] = NULL;
	return (res);
}
