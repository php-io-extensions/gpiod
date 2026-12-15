<?php

declare(strict_types=1);

/** Writes SUPPORT.md from the bundled gpiod.h: every function and constant it declares, and whether a stub binds it. */
$header = (string) file_get_contents(__DIR__.'/../lib/libgpiod/include/gpiod.h');
$header = (string) preg_replace('#/\*.*?\*/#s', '', $header);
preg_match_all('/\b(gpiod_\w+)\s*\(/', $header, $functions);
preg_match_all('/\b(GPIOD_\w+)/', $header, $constants);

$stubs = implode("\n", array_map(fn (string $stub): string => (string) file_get_contents($stub), glob(__DIR__.'/../stubs/*.stub.php')));
preg_match_all('/^function (\w+)\(/m', $stubs, $boundFunctions);
preg_match_all('/^const (\w+) =/m', $stubs, $boundConstants);

$tables = '';
$summary = [];
foreach ([
    'functions' => [array_unique($functions[1]), array_diff($boundFunctions[1], ['gpiod_errno'])],
    'constants' => [array_unique($constants[1]), $boundConstants[1]],
] as $kind => [$declared, $bound]) {
    if (array_diff($bound, $declared) !== []) {
        fwrite(STDERR, 'a stub names '.implode(', ', array_diff($bound, $declared)).", which gpiod.h does not declare\n");
        exit(1);
    }
    $summary[] = count($bound).' of '.count($declared)." {$kind}";
    $tables .= "\n## ".ucfirst($kind)."\n\n| Name | |\n| --- | --- |\n";
    foreach ($declared as $name) {
        $tables .= "| `{$name}` | ".(in_array($name, $bound, true) ? 'bound' : 'not bound')." |\n";
    }
}

$line = implode(' and ', $summary);
file_put_contents(__DIR__.'/../SUPPORT.md', "# libgpiod 2.2.5 support\n\n{$line} in `gpiod.h`.\n{$tables}");
echo $line, "\n";
