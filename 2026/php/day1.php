<?php

function result(array $arr): int {
    return array_reduce(array_keys($arr), function ($a, $b) {
        return $a *= $b;
    }, 1);
}

$hashMap = [];

$input = file('day1.txt');

foreach ($input as $line) {
    if (array_key_exists($line, $hashMap)) {
        $hashMap[$line]++;
        continue;
    }
    $hashMap[$line] = 1;
}


asort($hashMap);

$top3 = array_slice($hashMap, -3);
$least3 = array_slice($hashMap, 0, 3, true);

echo 'part one: ' . result($top3) . PHP_EOL;
echo 'part two: ' . result($least3) . PHP_EOL;
