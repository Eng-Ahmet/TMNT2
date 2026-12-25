using System;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Diagnostics;
using System.Reflection;
using System.Windows.Forms;

// Shared resources for the portable, embedded and update installers.
internal static class EditionBrand
{
    internal static bool Arabic=CultureInfo.CurrentUICulture.TwoLetterISOLanguageName=="ar";
    internal static string T(string english,string arabic) { return Arabic?arabic:english; }
    internal static RightToLeft Direction { get {return Arabic?RightToLeft.Yes:RightToLeft.No;} }

    internal static string Error(Exception error)
    {
        if (error is System.Net.WebException) return SetupImages.NetworkError((System.Net.WebException)error);
        if (error is UnauthorizedAccessException)
            return T("Access denied. Choose a writable folder.","تعذر الوصول. اختر مجلدًا يسمح بالكتابة.");
        if (error is PathTooLongException || error is ArgumentException || error is NotSupportedException)
            return T("Choose a valid, shorter local path.","اختر مسارًا محليًا صالحًا وأقصر.");
        if (error is DirectoryNotFoundException || error is FileNotFoundException)
            return T("A required file is missing. Run setup again.",
                "أحد الملفات المطلوبة مفقود. أعد تشغيل المثبّت.");
        if (error is InvalidDataException || error is IOException) return error.Message;
        return T("Setup could not finish. Check your files and retry.","تعذر إكمال التثبيت. تحقق من ملفاتك وأعد المحاولة.");
    }

    internal static ComboBox Apply(Form form, string repo, Action translate)
    {
        int w=form.ClientSize.Width, top=form.ClientSize.Height;
        int height=top+100, art=height/2;
        form.SuspendLayout();
        form.Icon=Icon.ExtractAssociatedIcon(Application.ExecutablePath);
        form.BackColor=Color.FromArgb(8,21,37);
        form.ClientSize=new Size(w+art,height);
        foreach (Control item in form.Controls) item.Left+=art;
        var picture=new PictureBox { SizeMode=PictureBoxSizeMode.StretchImage,
            Bounds=new Rectangle(0,0,art,height),TabStop=false };
        using (var stream=Assembly.GetExecutingAssembly().GetManifestResourceStream("Cover"))
        using (var source=Image.FromStream(stream)) picture.Image=new Bitmap(source);
        form.FormClosed+=delegate {picture.Image.Dispose();};
        form.Controls.Add(picture);
        var foot=new Panel {Bounds=new Rectangle(art,top,w,100),BackColor=Color.FromArgb(16,35,51),
                            RightToLeft=RightToLeft.No};
        form.Controls.Add(foot);
        var credit=new Label {
            Bounds=new Rectangle(24,10,w-48,24),ForeColor=Color.FromArgb(179,249,75),
            Font=new Font("Segoe UI",10.5f,FontStyle.Bold)};
        foot.Controls.Add(credit);
        var project=new LinkLabel { Bounds=new Rectangle(24,37,w-48,24),
            Text="github.com/"+repo,LinkColor=Color.FromArgb(153,219,253),
            ActiveLinkColor=Color.White,VisitedLinkColor=Color.LightBlue };
        project.LinkClicked+=delegate {
            try { Process.Start(new ProcessStartInfo("https://github.com/"+repo) {UseShellExecute=true}); }
            catch (Exception) {MessageBox.Show(form,project.Text);}
        };
        foot.Controls.Add(project);
        var notice=new Label { Bounds=new Rectangle(24,65,w-48,32),
            Font=new Font("Segoe UI",9.5f),ForeColor=Color.FromArgb(210,222,230)};
        foot.Controls.Add(notice);
        var language=new ComboBox {Name="SetupLanguage",DropDownStyle=ComboBoxStyle.DropDownList,
            Bounds=new Rectangle(art+w-174,22,148,34),RightToLeft=RightToLeft.No,TabIndex=0,
            FlatStyle=FlatStyle.Flat,BackColor=Color.FromArgb(38,66,87),ForeColor=Color.White};
        language.Items.AddRange(new object[]{"English","العربية"});
        language.SelectedIndexChanged+=delegate {
            Arabic=language.SelectedIndex==1;
            language.AccessibleName=T("Installer language","لغة المثبّت");
            credit.Text=T("Expanded Edition   /   Mod by ","تطوير النسخة المعدّلة   /   ")+"Ahmet Asaad Hammoud · Eng-Ahmet";
            credit.RightToLeft=notice.RightToLeft=Direction;
            notice.Text=T("Unofficial mod. The original game, characters and trademarks belong to their owners.",
                "تعديل مستقل غير رسمي. حقوق اللعبة الأصلية والشخصيات والعلامات محفوظة لأصحابها.");
            translate();
        };
        form.Controls.Add(language);
        language.SelectedIndex=Arabic?1:0;
        Rectangle work=Screen.FromControl(form).WorkingArea;
        if (form.Width>work.Width || form.Height>work.Height)
        {
            form.AutoScroll=true;
            form.AutoScrollMinSize=form.ClientSize;
            form.Size=new Size(Math.Min(form.Width,work.Width),Math.Min(form.Height,work.Height));
        }
        form.ResumeLayout();
        return language;
    }
}
