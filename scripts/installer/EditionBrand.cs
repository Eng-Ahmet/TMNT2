using System;
using System.Drawing;
using System.Diagnostics;
using System.Reflection;
using System.Windows.Forms;

// Shared resources for the portable, embedded and update installers.
internal static class EditionBrand
{
    internal static void Apply(Form form, string repo)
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
        foot.Controls.Add(new Label {
            Bounds=new Rectangle(24,10,w-48,24),ForeColor=Color.FromArgb(179,249,75),
            Font=new Font("Segoe UI",10.5f,FontStyle.Bold),
            Text="Expanded Edition   /   Mod by Ahmet Asaad Hammoud · Eng-Ahmet"});
        var project=new LinkLabel { Bounds=new Rectangle(24,37,w-48,24),
            Text="github.com/"+repo,LinkColor=Color.FromArgb(153,219,253),
            ActiveLinkColor=Color.White,VisitedLinkColor=Color.LightBlue };
        project.LinkClicked+=delegate {
            try { Process.Start(new ProcessStartInfo("https://github.com/"+repo) {UseShellExecute=true}); }
            catch (Exception) {MessageBox.Show(form,project.Text);}
        };
        foot.Controls.Add(project);
        foot.Controls.Add(new Label { Bounds=new Rectangle(20,65,w-42,31),RightToLeft=RightToLeft.Yes,
            Font=new Font("Segoe UI",9.5f),ForeColor=Color.FromArgb(210,222,230),
            Text="تعديل مستقل غير رسمي. حقوق اللعبة الأصلية والشخصيات والعلامات محفوظة لأصحابها."});
        form.ResumeLayout();
    }
}
