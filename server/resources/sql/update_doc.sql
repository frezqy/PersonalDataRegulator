UPDATE regulatory_acts 
SET 
    doc_number = :num,
    title = :title,
    category = :cat,
    publication_date = :date,
    status = :status
WHERE id = :id;