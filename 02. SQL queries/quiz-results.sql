-- MySQL coursework, answer statistics by subject and question label
select name_subject, (concat(left(name_question, 30),'...')) as Вопрос,
(count(attempt_id)) as Всего_ответов, ROUND((sum(is_correct)/count(testing_id)*100),2) as Успешность
from answer
join testing t using (answer_id)
join attempt using (attempt_id)
join subject using(subject_id)
join question q on q.question_id=t.question_id
group by 2,1
order by 1, Успешность desc, 2;
