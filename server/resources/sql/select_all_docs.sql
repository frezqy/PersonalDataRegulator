-- Получение списка всех нормативных актов с сортировкой по дате
SELECT 
    id, 
    doc_number, 
    title, 
    category, 
    publication_date, 
    status 
FROM regulatory_acts 
ORDER BY publication_date DESC;