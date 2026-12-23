const STORAGE_KEY = "student-management-private-v1";
let students = loadStudents();
let editingId = null;

const $ = (id) => document.getElementById(id);
const form = $("studentForm");

function loadStudents() {
  try {
    const saved = JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]");
    return Array.isArray(saved) ? saved : [];
  } catch { return []; }
}
function saveStudents() {
  localStorage.setItem(STORAGE_KEY, JSON.stringify(students));
  render();
}
function showToast(message) {
  const toast = $("toast");
  toast.textContent = message;
  toast.classList.add("show");
  clearTimeout(showToast.timer);
  showToast.timer = setTimeout(() => toast.classList.remove("show"), 2400);
}
function escapeHTML(value) {
  return String(value).replace(/[&<>"']/g, ch => ({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[ch]));
}
function grade(score) {
  if (score >= 90) return "A";
  if (score >= 80) return "B";
  if (score >= 70) return "C";
  if (score >= 60) return "D";
  if (score >= 50) return "E";
  return "F";
}
function resetForm() {
  form.reset();
  editingId = null;
  $("formTitle").textContent = "បញ្ចូលសិស្សថ្មី";
  $("saveButton").textContent = "＋ រក្សាទុកសិស្ស";
  $("cancelEdit").classList.add("hidden");
  $("studentId").disabled = false;
}
form.addEventListener("submit", (event) => {
  event.preventDefault();
  const id = Number($("studentId").value);
  const name = $("studentName").value.trim();
  const gender = $("studentGender").value;
  const score = Number($("studentScore").value);
  if (!Number.isSafeInteger(id) || id < 1) return showToast("សូមបញ្ចូល ID ជាចំនួនគត់វិជ្ជមាន។");
  if (!name) return showToast("សូមបញ្ចូលឈ្មោះសិស្ស។");
  if (!Number.isFinite(score) || score < 0 || score > 100) return showToast("ពិន្ទុត្រូវនៅចន្លោះ 0 ដល់ 100។");
  const duplicate = students.some(s => s.id === id && s.id !== editingId);
  if (duplicate) return showToast("ID នេះមានរួចហើយ។ សូមប្រើ ID ផ្សេង។");
  const record = { id, name, gender, score };
  if (editingId !== null) {
    const index = students.findIndex(s => s.id === editingId);
    if (index !== -1) students[index] = record;
    showToast("បានកែប្រែព័ត៌មានសិស្សរួចរាល់។");
  } else {
    students.push(record);
    showToast("បានរក្សាទុកសិស្សថ្មីរួចរាល់។");
  }
  resetForm();
  saveStudents();
});
$("cancelEdit").addEventListener("click", resetForm);

function editStudent(id) {
  const s = students.find(item => item.id === id);
  if (!s) return;
  editingId = id;
  $("studentId").value = s.id;
  $("studentId").disabled = true;
  $("studentName").value = s.name;
  $("studentGender").value = s.gender || "";
  $("studentScore").value = s.score;
  $("formTitle").textContent = "កែប្រែព័ត៌មានសិស្ស";
  $("saveButton").textContent = "រក្សាទុកការកែប្រែ";
  $("cancelEdit").classList.remove("hidden");
  window.scrollTo({top: 0, behavior: "smooth"});
}
function deleteStudent(id) {
  const s = students.find(item => item.id === id);
  if (!s || !confirm(`តើអ្នកប្រាកដថាចង់លុប ${s.name} (ID: ${id}) មែនទេ?`)) return;
  students = students.filter(item => item.id !== id);
  if (editingId === id) resetForm();
  saveStudents();
  showToast("បានលុបទិន្នន័យសិស្ស។");
}
function render() {
  const total = students.length;
  const avg = total ? students.reduce((sum,s) => sum + s.score, 0) / total : 0;
  $("totalCount").textContent = total;
  $("averageScore").textContent = total ? avg.toFixed(2) : "0.00";
  $("highestScore").textContent = total ? Math.max(...students.map(s => s.score)).toFixed(2) : "—";

  const query = $("searchInput").value.trim().toLowerCase();
  const sort = $("sortSelect").value;
  let list = students.filter(s => String(s.id).includes(query) || s.name.toLowerCase().includes(query));
  if (sort === "score-desc") list.sort((a,b) => b.score - a.score);
  if (sort === "score-asc") list.sort((a,b) => a.score - b.score);
  if (sort === "name") list.sort((a,b) => a.name.localeCompare(b.name));
  if (sort === "id") list.sort((a,b) => a.id - b.id);
  if (sort === "newest") list.sort((a,b) => students.indexOf(b) - students.indexOf(a));

  $("studentRows").innerHTML = list.length ? list.map((s,i) => `
    <tr>
      <td>${i+1}</td><td>${s.id}</td><td>${escapeHTML(s.name)}</td>
      <td>${escapeHTML(s.gender || "—")}</td><td class="score">${Number(s.score).toFixed(2)}</td>
      <td class="rank">${grade(Number(s.score))}</td>
      <td><div class="actions"><button class="edit-btn" data-edit="${s.id}">កែ</button><button class="delete-btn" data-delete="${s.id}">លុប</button></div></td>
    </tr>`).join("") : `<tr><td colspan="7" class="empty">${total ? "រកមិនឃើញលទ្ធផលទេ។" : "មិនទាន់មានទិន្នន័យសិស្សទេ។"}</td></tr>`;
  $("resultCount").textContent = `បង្ហាញ ${list.length} នាក់`;
}
$("studentRows").addEventListener("click", event => {
  const edit = event.target.closest("[data-edit]");
  const del = event.target.closest("[data-delete]");
  if (edit) editStudent(Number(edit.dataset.edit));
  if (del) deleteStudent(Number(del.dataset.delete));
});
$("searchInput").addEventListener("input", render);
$("sortSelect").addEventListener("change", render);
$("exportButton").addEventListener("click", () => {
  if (!students.length) return showToast("មិនមានទិន្នន័យសម្រាប់ Export ទេ។");
  const rows = [["ID","Name","Gender","Score","Grade"], ...students.map(s => [s.id,s.name,s.gender || "",s.score,grade(Number(s.score))])];
  const csv = "\uFEFF" + rows.map(row => row.map(v => `"${String(v).replace(/"/g,'""')}"`).join(",")).join("\r\n");
  const blob = new Blob([csv], {type:"text/csv;charset=utf-8;"});
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url; a.download = "students-backup.csv"; a.click();
  URL.revokeObjectURL(url);
  showToast("បាន Export CSV រួចរាល់។");
});
render();
