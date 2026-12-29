import numpy as np
from scipy.integrate import solve_ivp
from scipy.special import erf
import matplotlib.pyplot as plt

# 1. Параметры системы: dy/dt = A*y + f(t)
lam0 = 4.0
omega = 2.0 * np.sqrt(2.0)
p = 3.0 - 1j * omega  # p = 3 - 2*sqrt(2)*i

def system(t, y):
    y1, y2 = y
    dy1 = 4.0 * y1 - 2.0 * y2
    dy2 = 4.0 * y1 + 4.0 * y2 + 15.0 * np.exp(t) * np.sqrt(t)
    return [dy1, dy2]

# 2. Начальные условия и интервал интегрирования (t >= 0 из-за sqrt(t))
t0 = 0.1
tfin = 1.2
y0 = np.array([1.0, 0.0])

# Постоянные интегрирования через начальные условия
c1 = np.exp(-lam0 * t0) * (y0[0] * np.cos(omega * t0) + (y0[1] / np.sqrt(2.0)) * np.sin(omega * t0))
c2 = np.exp(-lam0 * t0) * (-np.sqrt(2.0) * y0[0] * np.sin(omega * t0) + y0[1] * np.cos(omega * t0))

# Первообразная F(t) = integral(exp(-p*t) * sqrt(t) dt) через функцию ошибок erf
def F_antideriv(t):
    sqrt_p = np.sqrt(p)
    return -(np.sqrt(t) / p) * np.exp(-p * t) + (np.sqrt(np.pi) / (2.0 * p * sqrt_p)) * erf(sqrt_p * np.sqrt(t))

# 3. Аналитическое решение задачи Коши
def y_exact(t):
    exp_part = np.exp(lam0 * t)
    y1_hom = exp_part * (c1 * np.cos(omega * t) - (c2 / np.sqrt(2.0)) * np.sin(omega * t))
    y2_hom = exp_part * (c1 * np.sqrt(2.0) * np.sin(omega * t) + c2 * np.cos(omega * t))

    Z = np.exp((lam0 - 1j * omega) * t) * (F_antideriv(t) - F_antideriv(t0))
    y1_part = (15.0 / np.sqrt(2.0)) * np.imag(Z)
    y2_part = 15.0 * np.real(Z)

    return y1_hom + y1_part, y2_hom + y2_part

# 4. Численное решение методом Рунге-Кутты 4(5)-го порядка с точностью 1e-8
t_eval = np.linspace(t0, tfin, 400)
sol = solve_ivp(system, [t0, tfin], y0, method='RK45', t_eval=t_eval, rtol=1e-8, atol=1e-8)

t = sol.t
y1_num, y2_num = sol.y[0], sol.y[1]
y1_an, y2_an = y_exact(t)

# 5. Расчёт невязок по каждой компоненте
res1 = y1_an - y1_num
res2 = y2_an - y2_num

print(f"Постоянные интегрирования: c1 = {c1:.6f}, c2 = {c2:.6f}")
print(f"Статус решателя: {sol.message}")
print(f"Макс. невязка y1: {np.max(np.abs(res1)):.2e} (отн.: {np.max(np.abs(res1)) / np.max(np.abs(y1_num)):.2e})")
print(f"Макс. невязка y2: {np.max(np.abs(res2)):.2e} (отн.: {np.max(np.abs(res2)) / np.max(np.abs(y2_num)):.2e})")

# 6. Построение графиков
fig, axes = plt.subplots(2, 2, figsize=(12, 8))

# Интегральные кривые y1(t), y2(t)
axes[0, 0].plot(t, y1_num, 'b-', linewidth=1.8, label='y1(t)')
axes[0, 0].plot(t, y2_num, 'g-', linewidth=1.8, label='y2(t)')
axes[0, 0].set_title('Интегральные кривые y1(t), y2(t)')
axes[0, 0].set_xlabel('t')
axes[0, 0].set_ylabel('y')
axes[0, 0].grid(True)
axes[0, 0].legend()

# Фазовая траектория (y1, y2)
axes[0, 1].plot(y1_num, y2_num, 'k-', linewidth=1.8, label='Фазовая траектория')
axes[0, 1].plot(y0[0], y0[1], 'r*', markersize=10, label='Начальная точка')
axes[0, 1].set_title('Фазовая траектория (y1, y2)')
axes[0, 1].set_xlabel('y1')
axes[0, 1].set_ylabel('y2')
axes[0, 1].grid(True)
axes[0, 1].legend()

# Невязка y1
axes[1, 0].plot(t, res1, color='crimson', linestyle='--', linewidth=3, label='y1_анал - y1_числ')
axes[1, 0].set_title('Невязка компоненты y1(t)')
axes[1, 0].set_xlabel('t')
axes[1, 0].set_ylabel('Невязка y1')
axes[1, 0].grid(True)
axes[1, 0].legend()

# Невязка y2
axes[1, 1].plot(t, res2, color='darkorange', linestyle='--', linewidth=3, label='y2_анал - y2_числ')
axes[1, 1].set_title('Невязка компоненты y2(t)')
axes[1, 1].set_xlabel('t')
axes[1, 1].set_ylabel('Невязка y2')
axes[1, 1].grid(True)
axes[1, 1].legend()

plt.tight_layout()
plt.show()