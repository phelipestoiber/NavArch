import sys
import os

# Adiciona o diretório 'python' ao path para encontrar o pacote 'naval'
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), "../python")))

import pytest
import naval

def test_wigley_generation():
    # Testa se a geração paramétrica do casco de Wigley funciona em Python
    L = 10.0
    B = 2.0
    T = 1.0
    hull = naval.generate_wigley(L, B, T, 40, 20)
    assert isinstance(hull, naval.Hull)

def test_ship_hull_load():
    ship = naval.Ship("SS Test")
    assert ship.name == "SS Test"
    # O carregamento de STL deve retornar False (pois ainda é um stub que retorna False)
    res = ship.load_hull("teste.stl")
    assert res is False
