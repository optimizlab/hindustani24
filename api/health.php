<?php
declare(strict_types=1);
require_once __DIR__ . '/helpers.php';
require_once __DIR__ . '/db.php';

try {
    $db = Database::getInstance();
    $cats = (int)$db->query('SELECT COUNT(*) AS c FROM ' . Database::table('categories'))->fetch()['c'];
    $sources = (int)$db->query('SELECT COUNT(*) AS c FROM ' . Database::table('sources'))->fetch()['c'];
    $news = (int)$db->query('SELECT COUNT(*) AS c FROM ' . Database::table('news'))->fetch()['c'];
    json_response([
        'success' => true,
        'app' => 'Hindustani24 API',
        'prefix' => DB_PREFIX,
        'counts' => ['categories' => $cats, 'sources' => $sources, 'news' => $news],
    ]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
