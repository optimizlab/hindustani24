<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

try {
    $db = Database::getInstance();
    $table = Database::table('news');
    [$page, $limit, $offset] = get_pagination_params();

    $where = ["status = 'published'"];
    $params = [];

    if (!empty($_GET['category']) && $_GET['category'] !== 'all') {
        $where[] = 'category = :category';
        $params[':category'] = $_GET['category'];
    }
    if (!empty($_GET['language'])) {
        $where[] = 'language = :language';
        $params[':language'] = $_GET['language'];
    }
    if (!empty($_GET['breaking'])) {
        $where[] = 'is_breaking = 1';
    }
    if (!empty($_GET['since'])) {
        $where[] = 'published_at > :since';
        $params[':since'] = (int)$_GET['since'];
    }
    if (!empty($_GET['q'])) {
        $where[] = '(title LIKE :q OR summary LIKE :q)';
        $params[':q'] = '%' . $_GET['q'] . '%';
    }

    $sql = "SELECT id, title, summary, content, language, category, source_name, source_url, author,
                   image_url, is_breaking, is_hero, is_sponsored, published_at
            FROM `$table`
            WHERE " . implode(' AND ', $where) . "
            ORDER BY is_breaking DESC, published_at DESC
            LIMIT :limit OFFSET :offset";

    $stmt = $db->getPDO()->prepare($sql);
    foreach ($params as $k => $v) {
        $stmt->bindValue($k, $v);
    }
    $stmt->bindValue(':limit', $limit, PDO::PARAM_INT);
    $stmt->bindValue(':offset', $offset, PDO::PARAM_INT);
    $stmt->execute();

    json_response(['success' => true, 'page' => $page, 'news' => $stmt->fetchAll()]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
