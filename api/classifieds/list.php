<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

try {
    $db = Database::getInstance();
    $table = Database::table('classifieds');
    [$page, $limit, $offset] = get_pagination_params();

    $where = ["status = 'published'"];
    $params = [];
    if (!empty($_GET['category']) && $_GET['category'] !== 'all') {
        $where[] = 'category = :category';
        $params[':category'] = $_GET['category'];
    }

    $sql = "SELECT id, category, language, title, description, price, location, seller_name, is_featured, is_verified, created_at
            FROM `$table` WHERE " . implode(' AND ', $where) . " ORDER BY is_featured DESC, created_at DESC LIMIT :limit OFFSET :offset";
    $stmt = $db->getPDO()->prepare($sql);
    foreach ($params as $k => $v) {
        $stmt->bindValue($k, $v);
    }
    $stmt->bindValue(':limit', $limit, PDO::PARAM_INT);
    $stmt->bindValue(':offset', $offset, PDO::PARAM_INT);
    $stmt->execute();

    json_response(['success' => true, 'page' => $page, 'listings' => $stmt->fetchAll()]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
