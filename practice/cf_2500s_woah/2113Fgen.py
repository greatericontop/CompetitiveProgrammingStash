
from random import *

def gen_xsmall():
    n = 4
    maxa = 6
    print(1)
    print(n)
    print(*[randint(1, maxa) for _ in range(n)])
    print(*[randint(1, maxa) for _ in range(n)])


def gen_small():
    n = 6
    maxa = 7
    print(1)
    print(n)
    print(*[randint(1, maxa) for _ in range(n)])
    print(*[randint(1, maxa) for _ in range(n)])
