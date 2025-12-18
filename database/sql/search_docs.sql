SELECT 
    id, doc_number, title, category, publication_date, status 
FROM regulatory_acts 
WHERE 
    doc_number ILIKE '%' || :query || '%' 
    OR title ILIKE '%' || :query || '%' 
ORDER BY publication_date DESC;