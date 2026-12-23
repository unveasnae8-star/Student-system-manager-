# Student Management System — Private Web Version

This is a browser-based adaptation of the C++ project in the GitHub repository.

## Features
- Add student records: ID, name, gender, score
- List all students and calculate total, average, and highest score
- Sort by score, name, ID, or insertion order
- Search by ID or name
- Update and delete records
- Export records to CSV for backup
- Responsive layout for phones and computers

## Private data behavior
Records are saved in the current browser's `localStorage`. Each browser profile/device has its own separate data. There is no server, account system, or cross-device sync. Anyone using the same browser profile on the same device may be able to access the stored records. Do not store sensitive student information here.

## Publish with GitHub Pages
1. Upload `index.html`, `style.css`, and `app.js` to the root of your GitHub repository.
2. Open repository **Settings → Pages**.
3. Under **Build and deployment**, choose **Deploy from a branch**.
4. Select branch `main` and folder `/ (root)`, then Save.
5. Wait for GitHub Pages to publish. The site URL will appear on the Pages settings screen.

The README file is documentation and is not required for the website to run.
