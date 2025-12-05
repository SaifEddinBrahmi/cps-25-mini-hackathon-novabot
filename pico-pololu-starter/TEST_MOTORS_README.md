# 🧪 Tests Moteurs - Guide d'Utilisation

## 📁 Fichiers de Test

### 1. `test_motors_simple.c` ⭐ (RECOMMANDÉ)
**Code ultra-simple pour tester chaque moteur individuellement**

#### Séquence de test :
1. **Moteur GAUCHE seul** - avant pendant 3s
2. STOP 2s
3. **Moteur DROIT seul** - avant pendant 3s
4. STOP 2s
5. **Les DEUX moteurs** - avant pendant 3s
6. STOP 2s
7. **Moteur GAUCHE** - arrière pendant 3s
8. STOP 5s
9. Répète la séquence

#### Utilisé pour :
- ✅ Vérifier que chaque moteur tourne
- ✅ Identifier quel moteur ne fonctionne pas
- ✅ Vérifier le sens de rotation
- ✅ Valider les pins GPIO

---

### 2. `test_motors.c` 
**Test complet avec plusieurs vitesses et mouvements**

#### Séquence de test :
1. Avant vitesse 100 (3s)
2. Avant vitesse 150 (3s)
3. Arrière vitesse 100 (3s)
4. Tourner droite (2s)
5. Tourner gauche (2s)

#### Utilisé pour :
- ✅ Tester différentes vitesses
- ✅ Tester les rotations
- ✅ Valider l'inversion du moteur droit

---

## 🔧 Comment Compiler et Flasher

### Option 1 : Modifier le CMakeLists.txt (Temporaire)

1. Ouvrez `CMakeLists.txt`
2. Remplacez :
```cmake
add_executable(main main.c)
```
Par :
```cmake
add_executable(main test_motors_simple.c)
# OU
add_executable(main test_motors.c)
```

3. Compilez :
```bash
cd build
cmake ..
make -j4
```

4. Flashez :
```bash
picotool load -x main.elf
```

---

### Option 2 : Ajouter un nouvel exécutable (Mieux)

1. Modifiez `CMakeLists.txt`, ajoutez APRÈS `add_executable(main main.c)` :
```cmake
# Test motors
add_executable(test_simple test_motors_simple.c)
pico_enable_stdio_usb(test_simple 1)
pico_enable_stdio_uart(test_simple 0)
pico_add_extra_outputs(test_simple)
target_link_libraries(test_simple pico_stdlib hardware_pwm)

add_executable(test_full test_motors.c)
pico_enable_stdio_usb(test_full 1)
pico_enable_stdio_uart(test_full 0)
pico_add_extra_outputs(test_full)
target_link_libraries(test_full pico_stdlib hardware_pwm)
```

2. Compilez :
```bash
cd build
cmake ..
make test_simple -j4
# OU
make test_full -j4
```

3. Flashez :
```bash
picotool load -x test_simple.elf
# OU
picotool load -x test_full.elf
```

---

## 📊 Pins GPIO Utilisés

| Signal | GPIO Pin | Description |
|--------|----------|-------------|
| MOTOR_LEFT_PWM | 14 | PWM vitesse moteur gauche |
| MOTOR_LEFT_DIR | 15 | Direction moteur gauche |
| MOTOR_RIGHT_PWM | 16 | PWM vitesse moteur droit |
| MOTOR_RIGHT_DIR | 17 | Direction moteur droit |

**⚠️ IMPORTANT** : Vérifiez ces pins dans la documentation de votre robot !

---

## 🔍 Diagnostic des Problèmes

### Problème : Moteur gauche ne s'arrête pas

**Causes possibles :**
1. ❌ PWM level pas mis à 0
2. ❌ GPIO DIR pas contrôlé correctement
3. ❌ Mauvais pin GPIO
4. ❌ Problème matériel (driver moteur)

**Solution avec test_motors_simple.c :**
```c
// Ligne qui arrête :
pwm_set_chan_level(left_slice, pwm_gpio_to_channel(MOTOR_LEFT_PWM), 0);
```

Si le moteur continue de tourner après cette ligne, le problème est **matériel** ou **mauvais pin**.

---

### Problème : Mauvais sens de rotation

**Si moteur droit tourne à l'envers :**
```c
// Dans set_motor(), inverser le speed pour le moteur droit
if (!is_left) {
    speed = -speed;  // Déjà fait dans test_motors.c
}
```

**Si moteur gauche tourne à l'envers :**
```c
// Inverser la direction :
gpio_put(MOTOR_LEFT_DIR, !forward);
```

---

### Problème : Moteur ne tourne pas du tout

1. ✅ Vérifier les pins GPIO dans la doc
2. ✅ Vérifier connexions physiques
3. ✅ Vérifier l'alimentation du robot
4. ✅ Tester l'autre moteur pour comparaison

---

## 📝 Moniteur Série (Serial Monitor)

Pour voir les messages de debug :

```bash
# Connecter au port série USB
minicom -D /dev/ttyACM0 -b 115200
# OU
screen /dev/ttyACM0 115200
```

Vous verrez :
```
=== TEST MOTEURS SIMPLE ===

1. MOTEUR GAUCHE AVANT - 3s
STOP

2. MOTEUR DROIT AVANT - 3s
STOP
...
```

---

## 🎯 Valeurs PWM

| Vitesse | PWM Level | % Puissance |
|---------|-----------|-------------|
| 0 | 0 | 0% (arrêt) |
| 100 | ~390 | 39% |
| 150 | ~590 | 59% |
| 200 | ~780 | 78% |
| 255 | 1000 | 100% |

PWM_TOP = 1000, donc :
```
pwm_level = (vitesse × 1000) / 255
```

---

## ✅ Checklist de Test

- [ ] Compiler `test_motors_simple.c`
- [ ] Flasher sur le robot
- [ ] Observer moteur gauche seul
- [ ] Observer moteur droit seul
- [ ] Observer les deux ensemble
- [ ] Vérifier que les moteurs s'arrêtent
- [ ] Noter les observations
- [ ] Ajuster les pins si nécessaire
- [ ] Retester avec `test_motors.c`
- [ ] Retourner à `main.c` quand tout fonctionne

---

## 🔙 Retour au Code Principal

Une fois les tests OK, revenez à votre `main.c` :

```bash
cd build
# Modifier CMakeLists.txt pour utiliser main.c
cmake ..
make -j4
picotool load -x main.elf
```

---

**Bonne chance pour les tests ! 🚀**
