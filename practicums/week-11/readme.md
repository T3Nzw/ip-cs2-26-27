# Седмица 11 - Holiday special

## Задача 1
С наближаването на зимните празници, Вашите програмистки умения са потърсени от най-значителната фигура в детските умове — онлайн магазинът “Азот”. Тази година, вместо стандартни колички в онлайн магазина, те са решили да направят поръчването още по-магично, като го преобразуват във формата на списък с желания. Сървърът им никога не е имал проблеми и е работил чудесно, но по “Коледа стават чудеса!” и в квартала, в който се намира сървърът им, спира тока. Единственото останало са два текстови файла: този, който държи наличните продукти и този, който пази списъците със желания на потребителите!

Азот искат от Вас да напишете програма, която прочита двата файла от клавиатурата и да създава файл от поръчките, които следва да се изпратят.

- Азот има безкраен инвентар! Въпреки това, всеки клиент има право на 1 брой от всеки посочен в списъка му продукт.
- Ако желание не може да се изпълни напълно, то не се изпълнява частично и за него не се създава поръчка. За такива желания се иска да създадете списък с учтиви извинения към разочарованите клиенти.

Азот Ви предоставя следната секретна информация за кодировките на файловете:
- Файл с продукти:
    - Всеки продукт има следния вид: `<име на продукт>:<цена>;`.
    - Символите в даден продукт са не повече от 511.
    - Нито един продукт не съдържа символа `.` и той се използва за край на файла.
    - Цените са положителни числа с не повече от две цифри след десетичната запетая.
- Файл с желания:
    - Всяко желание има следния вид: `<име на клиент>[<име на продукт #1>,...<име на продукт #n>]\n`.
    - Символите в дадено желание са не повече от 2047.
    - Нито едно желание не съдържа символа `|` и той се използва за край на файла.
    - Всеки клиент има поне едно желание!
- Файл с готови поръчки:
    - Всяка готова поръчка има следния вид: `<име на клиент>:<финална цена>;`
    - Нито една готова поръчка не съдържа символа `.` и той се използва за край на файла.
- Файл с учтиви извинения:
    - Всяко учтиво извинение има следния вид: `We are so sorry <име на клиент>! We couldn't fulfil your order!\n`.
    - Нито едно учтиво извинение не съдържа символа `|` и той се използва за край на файла.

Програмата Ви трябва да прочете файла с продуктите и файла с желанията, които ще бъдат разделени от символа `'\n'` и да създава и отпечата на екрана файловете с готови поръчки и учтиви извинения, отново разделени от символа `'\n'`.

Забележка: Задача не изисква работа с файлове! За целите на задачата “файл” означава низ с произволна дължина! С други думи, от Вас се иска да прочетете два низа с произволна дължина, да ги обработите спрямо условието, и да отпечатате получените 2 низа.

Примери:

Вход #1:
```
Wireless Headphones:89.99;LEGO Christmas Train:64.50;Smart Watch:159.00;Espresso Machine:199.95;Winter Wool Scarf:24.50;Instant Camera:79.90;Gaming Mouse:39.99;Snow Globe:14.99;.
Alexander Petrov[Wireless Headphones,LEGO Christmas Train]
Maria Ivanova[Smart Watch,Instant Camera]
Georgi Dimitrov[Gaming Mouse,Wireless Headphones]
Elena Nikolova[Espresso Machine,Winter Wool Scarf]
Nikolay Georgiev[Vintage Vinyl Player,LEGO Christmas Train]
|
```
Изход #1:
```
Alexander Petrov:154.49;Maria Ivanova:238.90;Georgi Dimitrov:129.98;Elena Nikolova:224.45;.
We are so sorry Nikolay Georgiev! We couldn't fulfil your order!
|
```

Вход #2:
```
Wireless Headphones:89.99;Mechanical Keyboard:119.50;LEGO Christmas Village:74.99;Electric Guitar:249.99;Smart Watch:159.00;Espresso Machine:199.95;Winter Wool Scarf:24.50;Portable Bluetooth Speaker:45.99;Digital Drawing Tablet:135.00;Board Game Collection:59.99;Instant Camera:79.90;Gaming Mouse:39.99;Personalized Photo Album:29.95;Star Projector:32.50;Electric Blanket:54.99;Mini Projector:109.00;Leather Wallet:34.99;Robot Vacuum Cleaner:229.99;Scented Candle Set:19.99;Vintage Vinyl Player:149.50;Snow Globe:14.99;Chocolate Gift Box:22.50;Silk Pajamas:65.00;.
Alexander Petrov[Wireless Headphones,Mechanical Keyboard,Gaming Mouse]
Maria Ivanova[LEGO Christmas Village,Board Game Collection,Personalized Photo Album]
Georgi Dimitrov[Electric Guitar,Portable Bluetooth Speaker,Winter Wool Scarf]
Elena Nikolova[Smart Watch,Instant Camera,Personalized Photo Album]
Nikolay Georgiev[Espresso Machine,Winter Wool Scarf,Scented Candle Set]
Victoria Petrova[Digital Drawing Tablet,Star Projector,Wireless Headphones]
Stefan Todorov[Gaming Mouse,Mechanical Keyboard,Mini Projector]
Desislava Marinova[Electric Blanket,Scented Candle Set,Personalized Photo Album]
Martin Stoyanov[Robot Vacuum Cleaner,Smart Watch,Portable Bluetooth Speaker]
Gabriela Hristova[Vintage Vinyl Player,Instant Camera,Board Game Collection]
Ivan Dimitrov[LEGO Christmas Village,Mini Projector,Star Projector]
Katerina Angelova[Leather Wallet,Winter Wool Scarf,Scented Candle Set]
Boris Vasilev[Electric Guitar,Wireless Headphones,Smart Watch]
Simona Koleva[Espresso Machine,Personalized Photo Album,Instant Camera]
Daniel Petrov[Mechanical Keyboard,Gaming Mouse,Digital Drawing Tablet]
Ralitsa Ivanova[Electric Blanket,Star Projector,Portable Bluetooth Speaker]
Petar Nikolov[Robot Vacuum Cleaner,Mini Projector,LEGO Christmas Village]
Mila Georgieva[Vintage Vinyl Player,Board Game Collection,Leather Wallet]
Todor Aleksandrov[Electric Guitar,Digital Drawing Tablet,Wireless Headphones]
Yana Dimitrova[Smart Watch,Instant Camera,Winter Wool Scarf]
Kristian Stoyanov[Drone with Camera,Nintendo Switch,Wireless Headphones]
Polina Vasileva[Luxury Fountain Pen,Smart Watch,Chocolate Gift Box]
Emil Hristov[Gaming Laptop,Mechanical Keyboard,Electric Blanket]
Nadezhda Petrova[Diamond Necklace,Personalized Photo Album,Silk Pajamas]
|
```
Изход #2:
```
Alexander Petrov:249.48;Maria Ivanova:164.93;Georgi Dimitrov:320.48;Elena Nikolova:268.85;Nikolay Georgiev:244.44;Victoria Petrova:257.49;Stefan Todorov:268.49;Desislava Marinova:104.93;Martin Stoyanov:434.98;Gabriela Hristova:289.39;Ivan Dimitrov:216.49;Katerina Angelova:79.48;Boris Vasilev:498.98;Simona Koleva:309.80;Daniel Petrov:294.49;Ralitsa Ivanova:133.48;Petar Nikolov:413.98;Mila Georgieva:244.48;Todor Aleksandrov:474.98;Yana Dimitrova:263.40;.
We are so sorry Kristian Stoyanov! We couldn't fulfil your order!
We are so sorry Polina Vasileva! We couldn't fulfil your order!
We are so sorry Emil Hristov! We couldn't fulfil your order!
We are so sorry Nadezhda Petrova! We couldn't fulfil your order!
|
```

## Задача 2
Коледа е! На сутринта получавате лаптопоподобна машинка, която може да изпълнява само С++ код, който Вие сте написали… Защо? Чичо Ви бил чул, че била много полезна за ФМИ! 

Семейната вечеря минава и при Вас идва малкият Ви братовчед! Той също е чул, че можете да програмирате и Ви носи правилата на следната игра:

**Разтопи снежния човек! Правила:**
1. Играч #1 си намисля дума съставена от латински букви (играта не различава малки от главни латински букви).
2. Играч #1 чертае толкова `_` колкото букви има думата.
3. Играч #2 казва латинска буква:
    - Ако буквата е в думата на играч #1, то играч едно попълва всички нейни срещания, като премахва съответните `_` и на тяхно място поставя посочената буква.
    - Ако буквата не е в думата на играч #1, то той "увеличава своята духалка с една степен".
    - Играч #2 може да се пробва да познае цялата дума по всяко едно време, но ако не я познае, играч #1 увеличава своята духалка с две степени, вместо с една!
    - Играч #2 може да пробва дадена буква само веднъж (това правило му помага, не го ограничава)!
4. Ако степента на духалката на играч #1, стане по-голяма или равна на 8, снежния човек на играч #2 му става твърде топло и се разтапя! Следователно победител е играч #1 и играта приключва!
5. Ако играч #2 познае думата на играч #1, то играч #2 печели и играта приключва!
6. Ако нито 4., нито 5., играта продължава от 3.!

Колкото и да не Ви се занимава, след семейното пиршество, няма как да откажете на милите очички на Вашият братовчед! Поемате си дъх и му обещавате, че до час ще може заедно да играете на играта на подаръка от чичо Ви!

Напишете играта, спрямо указаните правила.

## Задача 3
Коледа мина! Наближава Нова година, а Вие тайно се надявате, че ще пишете код чак догодина! Докато галите котките на село и се наслаждавате на тишината, през входната врата връхлитат баба Ви и кметът на селото. 

Кметът е амбициозен и иска да се бори за титлата “Най-иновативно село на Балканите”. Има само един проблем, няма как да го постигне, ако на Нова година отново има обикновена шумна заря. Комитетът на наградата му е споделил, че модерните места за живеене мислят за животните и околната среда и би било неприемливо да му връчат наградата, ако не направи светлинно шоу вместо заря!

Докато все още се чудите защо слушате тази история, кметът Ви споделя, че баба Ви се е похвалила с Вашите програмистки умения на Кафето тази сутрин! Затова кметът учтиво Ви моли да напишете програмен фрагмент, който да “преработва инструкции от човешки на лазерен език”, като Ви връчва следните изисквания, които е получил след кратък разговор с ИИ:

- Фасадата на дадена сграда се представя като матрица.
- Трябва да се напише функция, която да приема матрица от символи, нейните размери, инструкциите за лазера, техният брой, както и началните координати на лазера, които по подразбиране са `0, 0`!
- Лазера приема инструкции от вида: `<посока>x<брой стъпки>-<цвят>;`.
- Възможните посоките са: `u` - нагоре; `d` - надолу; `l` - налява; `r` - надясно; `ul` - диагонал "горе-ляво"; `ur` - диагонал "горе-дясо"; `dl` - диагонал "долу-ляво"; `dr` - диагонал "долу-дясо".
- "брой стъпки" определя колко полета да се премести лазера в съответната посока. При преместване лазера оставя диря, която следва да се оцвети с "цвят".
- Ако дадени стъпки излизат от фасадата на сградата, програмата се прекартява с подходяща грешка!
- Броят стъпки може да бъде само цяло неотрицателно число.
- Броят стъпки не включва и текущото поле!
- Цветовете са произволни символи, които да се заместят при движението на лазера.
- Цветовете винаги са точно един символ.
- В началото матрицата съдържа само елементът `' '`, който ще приемаме за "празна клетка". Възможно е да има инструкция, чийто цвят е `' '`!

Напишете функцията спрямо дадените Ви изисквания!

Примерен вход:
```
11 9
15
rx8-R
dx8-R
lx8-R
ux8-R
rx4-Y
dx8-Y
ux4-Y
lx4-Y
rx8-Y
ux4-Y
lx4-Y
ulx2-Y
rx2-Y
rx2-Y
dlx2-Y
2 0
```

Примерен изход:
```
    Y Y Y Y Y    
      Y   Y      
R Y Y Y Y Y Y Y Y
R       Y       Y
R       Y       Y
R       Y       Y
Y Y Y Y Y Y Y Y Y
R       Y       R
R       Y       R
R       Y       R
R R R R Y R R R R
```


### Бонус: 
Напишете и функцията, която да отпечатва финалната матрица. Написахте *"език"*, с който можете да си рисувате фигурки като:
```
11 11
10
urx1-H
rx2-H
drx2-H
dx2-H
dlx5-H
ulx5-H
ux2-H
urx2-H
rx2-H
drx1-H
1 5
```
или
```
23 31
23
dx1-G
dlx5-G
rx3-G
dlx5-G
rx4-G
dlx5-G
rx5-G
dx5-G
rx6-G
ux5-G
rx5-G
ulx5-G
rx4-G
ulx5-G
rx3-G
ulx5-G
dx3-Y
dlx3-Y
rx6-Y
dlx3-Y
rx6-Y
dlx3-Y
lx6-Y
0 15
```
или дори
```
25 25
60
ux6-L
rx3-L
drx1-L
rx2-L
ux1-L
ulx1-L
urx2-L
rx1-L
urx3-L
lx2-L
ux2-L
urx1-L
ux1-L
lx1-L
dlx1-L
lx1-L
ux1-L
ulx1-L
dlx1-L
dx1-L
dlx2-L
ux4-L
urx1-L
ux3-L
lx1-L
dlx1-L
ux1-L
ulx1-L
ux1-L
ulx1-L
dx1-L
dlx1-L
dx1-L
dlx1-L
lx1-L
ulx1-L
dx4-L
drx1-L
dx3-L
ulx1-L
ux1-L
ulx2-L
dx1-L
dlx1-L
lx1-L
ulx1-L
lx1-L
dx2-L
drx1-L
dx1-L
lx2-L
drx2-L
rx1-L
drx3-L
dx1-L
dlx1-L
rx3-L
urx1-L
rx2-L
dx6-L
24 12
```