<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

try {
    $db = Database::getInstance();
    $table = Database::table('categories');
    $rows = $db->query("SELECT id, name_hi, name_en, emoji, sort_order FROM `$table` WHERE active = 1 ORDER BY sort_order ASC")->fetchAll();
    json_response(['success' => true, 'categories' => $rows]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
